#!/usr/bin/env python3
"""
Read binary ADXL345 frames from ESP8266 and visualize:
1) Instant acceleration trend (last sample per 1-second window, X/Y/Z)
2) FFT spectrum for X axis
3) FFT spectrum for Y axis
4) FFT spectrum for Z axis

ESP8266 frame format (little-endian):
  uint32 magic (0xA55A5AA5)
  uint32 seq
  uint16 sampleCount
  uint16 sampleRateHz
  float meanX
  float meanY
  float meanZ
  float vib
  followed by sampleCount * 3 * int16: ax, ay, az raw counts
"""

from __future__ import annotations

import argparse
from collections import deque
import queue
import re
import struct
import threading
import zlib
from dataclasses import dataclass

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation

try:
    import serial
    from serial.tools import list_ports
except ImportError as exc:  # pragma: no cover
    raise SystemExit(
        "Missing dependency: pyserial\n"
        "Install with: pip install pyserial matplotlib numpy"
    ) from exc


MAGIC = 0xA55A5AA5
FRAME_VERSION = 2
MAGIC_BYTES = struct.pack("<I", MAGIC)
HEADER_FMT = "<I H I H H I B B H 16s f f f f"
HEADER_SIZE = struct.calcsize(HEADER_FMT)
LSB_PER_G = 256.0  # ADXL345 FULL_RES scale: ~3.9mg/LSB


@dataclass
class Frame:
    version: int
    seq: int
    n: int
    fs: int
    timestamp_ms: int
    timestamp_ms64: int
    axes: int
    range_g: int
    flags: int
    uuid_hex: str
    mean_x: float
    mean_y: float
    mean_z: float
    vib: float
    samples_g: np.ndarray  # shape (n, 3)


class BinaryFrameReader(threading.Thread):
    def __init__(self, port: str, baud: int, out_q: queue.Queue[Frame]) -> None:
        super().__init__(daemon=True)
        self.port = port
        self.baud = baud
        self.out_q = out_q
        self._stop = threading.Event()
        self._last_ts32: int | None = None
        self._epoch: int = 0

    def stop(self) -> None:
        self._stop.set()

    def _extend_ts32(self, ts32: int) -> int:
        if self._last_ts32 is not None and ts32 < self._last_ts32:
            # millis() wrapped (uint32 overflow after ~49.7 days)
            self._epoch += 1
        self._last_ts32 = ts32
        return (self._epoch << 32) | ts32

    def run(self) -> None:  # pragma: no cover
        try:
            with serial.Serial(self.port, self.baud, timeout=0.2) as ser:
                print(f"[UART] Connected: {self.port} @ {self.baud}")
                buf = bytearray()
                while not self._stop.is_set():
                    chunk = ser.read(8192)
                    if chunk:
                        buf.extend(chunk)

                    while True:
                        pos = buf.find(MAGIC_BYTES)
                        if pos < 0:
                            if len(buf) > HEADER_SIZE:
                                del buf[:-HEADER_SIZE]
                            break
                        if pos > 0:
                            del buf[:pos]

                        if len(buf) < HEADER_SIZE:
                            break

                        (magic, ver, seq, n, fs, ts_ms, axes, range_g, flags, uuid_raw,
                         mx, my, mz, vib) = struct.unpack_from(HEADER_FMT, buf, 0)
                        if magic != MAGIC:
                            del buf[0:1]
                            continue
                        if ver != FRAME_VERSION:
                            del buf[0:1]
                            continue

                        payload_size = int(n) * 3 * 2
                        crc_size = 4
                        frame_size = HEADER_SIZE + payload_size + crc_size
                        if len(buf) < frame_size:
                            break

                        payload = bytes(buf[HEADER_SIZE:HEADER_SIZE + payload_size])
                        frame_crc_recv = struct.unpack_from("<I", buf, HEADER_SIZE + payload_size)[0]
                        frame_crc_calc = (zlib.crc32(bytes(buf[:HEADER_SIZE + payload_size])) & 0xFFFFFFFF)
                        if frame_crc_calc != frame_crc_recv:
                            del buf[0:1]
                            continue

                        arr = np.frombuffer(payload, dtype="<i2").astype(np.float32).reshape((n, 3))
                        arr /= LSB_PER_G
                        uuid_hex = uuid_raw.hex()

                        ts64 = self._extend_ts32(ts_ms)
                        frame = Frame(
                            version=ver,
                            seq=seq,
                            n=n,
                            fs=fs,
                            timestamp_ms=ts_ms,
                            timestamp_ms64=ts64,
                            axes=axes,
                            range_g=range_g,
                            flags=flags,
                            uuid_hex=uuid_hex,
                            mean_x=mx,
                            mean_y=my,
                            mean_z=mz,
                            vib=vib,
                            samples_g=arr,
                        )
                        self.out_q.put(frame)
                        del buf[:frame_size]
        except serial.SerialException as e:
            print(f"[UART] Error: {e}")


CAPTURE_RE = re.compile(
    r"Captured\s+(\d+)\s+samples.*Window=([0-9]*\.?[0-9]+)s,\s+effective\s+Fs=([0-9]*\.?[0-9]+)\s+S/s",
    re.IGNORECASE,
)
FIRST_LAST_RE = re.compile(
    r"First:\s*x=([-+]?\d+)\s+y=([-+]?\d+)\s+z=([-+]?\d+)\s+\|\s+Last:\s*x=([-+]?\d+)\s+y=([-+]?\d+)\s+z=([-+]?\d+)",
    re.IGNORECASE,
)


class TextFrameReader(threading.Thread):
    def __init__(self, port: str, baud: int, out_q: queue.Queue[Frame]) -> None:
        super().__init__(daemon=True)
        self.port = port
        self.baud = baud
        self.out_q = out_q
        self._stop = threading.Event()
        self._pending_n = 0
        self._pending_fs = 0.0
        self._seq = 0

    def stop(self) -> None:
        self._stop.set()

    def run(self) -> None:  # pragma: no cover
        try:
            with serial.Serial(self.port, self.baud, timeout=0.5) as ser:
                print(f"[UART] Connected: {self.port} @ {self.baud} (text mode)")
                while not self._stop.is_set():
                    raw = ser.readline()
                    if not raw:
                        continue
                    line = raw.decode(errors="ignore").strip()
                    if not line:
                        continue

                    m_cap = CAPTURE_RE.search(line)
                    if m_cap:
                        self._pending_n = int(m_cap.group(1))
                        self._pending_fs = float(m_cap.group(3))
                        continue

                    m_fl = FIRST_LAST_RE.search(line)
                    if not m_fl:
                        continue

                    vals = [int(v) for v in m_fl.groups()]
                    first = np.array(vals[:3], dtype=np.float32) / LSB_PER_G
                    last = np.array(vals[3:], dtype=np.float32) / LSB_PER_G
                    samples = np.vstack([first, last])

                    n = self._pending_n if self._pending_n > 0 else 2
                    fs = int(round(self._pending_fs)) if self._pending_fs > 0 else 0
                    mean_xyz = np.mean(samples, axis=0)

                    fr = Frame(
                        version=FRAME_VERSION,
                        seq=self._seq,
                        n=n,
                        fs=fs,
                        timestamp_ms=0,
                        timestamp_ms64=0,
                        axes=3,
                        range_g=0,
                        flags=0,
                        uuid_hex="",
                        mean_x=float(mean_xyz[0]),
                        mean_y=float(mean_xyz[1]),
                        mean_z=float(mean_xyz[2]),
                        vib=0.0,
                        samples_g=samples,
                    )
                    self._seq += 1
                    self.out_q.put(fr)
                    self._pending_n = 0
                    self._pending_fs = 0.0
        except serial.SerialException as e:
            print(f"[UART] Error: {e}")


def compute_fft(samples: np.ndarray, fs: int) -> tuple[np.ndarray, np.ndarray]:
    n = samples.size
    if n < 8:
        return np.array([]), np.array([])

    x = samples - np.mean(samples)
    win = np.hanning(n)
    xw = x * win
    spec = np.fft.rfft(xw)
    mag = np.abs(spec) * (2.0 / np.sum(win))
    freq = np.fft.rfftfreq(n, d=1.0 / max(fs, 1))
    return freq, mag


def auto_detect_port() -> str:
    ports = list(list_ports.comports())
    if not ports:
        raise SystemExit("No serial port found. Plug in ESP8266 or pass --port manually.")

    scored: list[tuple[int, str]] = []
    for p in ports:
        dev = (p.device or "").lower()
        desc = (p.description or "").lower()
        # Skip virtual/system ports that are almost never the ESP8266 data port.
        if "bluetooth" in dev or "bluetooth" in desc:
            continue

        score = 0
        if "usbmodem" in dev:
            score += 100
        if "usbserial" in dev:
            score += 95
        if "ttyacm" in dev:
            score += 90
        if "ttyusb" in dev:
            score += 85
        if dev.startswith("com"):
            score += 80

        if any(k in desc for k in ("cp210", "ch340", "usb serial", "uart", "espressif", "silicon labs")):
            score += 25
        if "incoming" in dev or "debug-console" in dev:
            score -= 50

        # Keep unknown ports as low-priority fallback.
        scored.append((score, p.device))

    if not scored:
        raise SystemExit("No usable serial port detected. Pass --port manually.")

    scored.sort(key=lambda x: (-x[0], x[1]))
    candidates = [dev for _, dev in scored]
    print("[UART] Detected ports:", ", ".join(candidates))
    return candidates[0]


def main() -> None:
    parser = argparse.ArgumentParser(description="ADXL345 UART FFT viewer")
    parser.add_argument("--port", default="", help="Serial port, e.g. /dev/cu.usbmodem143201 or COM5")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument(
        "--mode",
        choices=["text", "binary"],
        default="binary",
        help="Reader mode: 'text' for current firmware logs, 'binary' for packed UART frames",
    )
    parser.add_argument("--plot-period", type=float, default=0.5, help="Seconds per displayed instant point")
    parser.add_argument("--max-points", type=int, default=100, help="Max stored points in instant chart")
    parser.add_argument("--inst-y-min", type=float, default=-8.0, help="Fixed Y min for instant chart (g)")
    parser.add_argument("--inst-y-max", type=float, default=8.0, help="Fixed Y max for instant chart (g)")
    parser.add_argument("--fft-y-max", type=float, default=1.0, help="Fixed Y max for FFT charts (g)")
    parser.add_argument("--list-ports", action="store_true", help="List serial ports and exit")
    args = parser.parse_args()

    if args.list_ports:
        ports = list(list_ports.comports())
        if not ports:
            print("No serial ports found.")
        else:
            for p in ports:
                print(f"{p.device}  -  {p.description}")
        return

    selected_port = args.port.strip() if args.port else ""
    if not selected_port:
        selected_port = auto_detect_port()
        print(f"[UART] Auto-selected port: {selected_port}")

    q: queue.Queue[Frame] = queue.Queue(maxsize=16)
    reader: threading.Thread
    if args.mode == "binary":
        reader = BinaryFrameReader(selected_port, args.baud, q)
    else:
        reader = TextFrameReader(selected_port, args.baud, q)
    reader.start()

    stream_t = []
    stream_x = []
    stream_y = []
    stream_z = []
    fs_t = []
    fs_v = []
    stream_buffer: deque[tuple[float, float, float]] = deque()
    stream_fs = 1000
    point_index = 0

    fig, axes = plt.subplots(4, 1, figsize=(11, 9), constrained_layout=True)
    fig.suptitle("ADXL345 Acceleration Viewer")

    ax_mean, ax_fx, ax_fy, ax_fz = axes

    line_mx, = ax_mean.plot([], [], label="inst X (g)", color="#22d3ee")
    line_my, = ax_mean.plot([], [], label="inst Y (g)", color="#34d399")
    line_mz, = ax_mean.plot([], [], label="inst Z (g)", color="#f59e0b")
    ax_mean.set_ylabel("g")
    ax_mean.set_xlabel("time (s)")
    ax_mean.grid(alpha=0.3)
    ax_mean.legend(loc="upper right")
    ax_mean.set_ylim(args.inst_y_min, args.inst_y_max)

    line_fx, = ax_fx.plot([], [], color="#60a5fa")
    line_fy, = ax_fy.plot([], [], color="#c084fc")
    line_fz, = ax_fz.plot([], [], color="#f472b6")
    fft_bars_x = []
    fft_bars_y = []
    fft_bars_z = []

    if args.mode == "text":
        fig.suptitle("ADXL345 I2C Text Monitor: Instant Trend + Effective Fs")
        ax_fx.set_title("Effective sample rate per capture frame")
        ax_fx.set_ylabel("S/s")
        ax_fx.set_xlabel("frame")
        ax_fx.grid(alpha=0.3)
        ax_fy.set_visible(False)
        ax_fz.set_visible(False)
    else:
        fig.suptitle("ADXL345 Binary Frames: Instant Trend + FFT per axis")
        ax_fx.set_title("FFT X axis")
        ax_fy.set_title("FFT Y axis")
        ax_fz.set_title("FFT Z axis")
        for ax in (ax_fx, ax_fy, ax_fz):
            ax.set_ylabel("|A| (g)")
            ax.set_xlabel("Hz")
            ax.grid(alpha=0.3)
            ax.set_ylim(0, args.fft_y_max)

    info = fig.text(0.02, 0.01, "Waiting for frames...", fontsize=10)
    latest = {"frame": None}
    interval_ms = 20

    def draw_fft_bars(ax, bars_ref, freq: np.ndarray, mag: np.ndarray, color: str) -> None:
        for b in bars_ref:
            b.remove()
        bars_ref.clear()
        if freq.size == 0 or mag.size == 0:
            return
        width = float(freq[1] - freq[0]) if freq.size > 1 else 1.0
        container = ax.bar(freq, mag, width=width, color=color, edgecolor=color, linewidth=0.2, alpha=0.8)
        bars_ref.extend(container.patches)

    def update(_frame_idx: int):
        nonlocal stream_fs, point_index
        got_new_frame = False
        while True:
            try:
                fr = q.get_nowait()
            except queue.Empty:
                break
            latest["frame"] = fr
            got_new_frame = True
            if fr.fs > 0:
                stream_fs = fr.fs
            rows = int(fr.samples_g.shape[0]) if fr.samples_g.ndim == 2 else 0
            for i in range(rows):
                stream_buffer.append(
                    (
                        float(fr.samples_g[i, 0]),
                        float(fr.samples_g[i, 1]),
                        float(fr.samples_g[i, 2]),
                    )
                )

        if latest["frame"] is None:
            return [line_mx, line_my, line_mz, line_fx, line_fy, line_fz]

        fr = latest["frame"]
        advanced = False
        if args.mode == "text":
            if got_new_frame:
                sx = float(fr.samples_g[-1, 0])
                sy = float(fr.samples_g[-1, 1])
                sz = float(fr.samples_g[-1, 2])
                stream_t.append(float(fr.seq))
                stream_x.append(sx)
                stream_y.append(sy)
                stream_z.append(sz)
                if fr.fs > 0:
                    fs_t.append(float(fr.seq))
                    fs_v.append(float(fr.fs))
                advanced = True
        else:
            samples_per_point = max(1, int(round(max(args.plot_period, 0.001) * max(stream_fs, 1))))
            while len(stream_buffer) >= samples_per_point:
                for _ in range(samples_per_point - 1):
                    stream_buffer.popleft()
                sx, sy, sz = stream_buffer.popleft()
                stream_t.append(point_index * args.plot_period)
                stream_x.append(sx)
                stream_y.append(sy)
                stream_z.append(sz)
                point_index += 1
                advanced = True

        max_points = max(1, args.max_points)
        if len(stream_t) > max_points:
            trim = len(stream_t) - max_points
            del stream_t[:trim]
            del stream_x[:trim]
            del stream_y[:trim]
            del stream_z[:trim]
        if len(fs_t) > max_points:
            trim = len(fs_t) - max_points
            del fs_t[:trim]
            del fs_v[:trim]

        if advanced:
            line_mx.set_data(stream_t, stream_x)
            line_my.set_data(stream_t, stream_y)
            line_mz.set_data(stream_t, stream_z)
            ax_mean.set_ylim(args.inst_y_min, args.inst_y_max)
            # Keep X axis fixed to a sliding window of max_points.
            if args.mode == "binary":
                window = max(1, args.max_points) * max(args.plot_period, 0.001)
                x_end = stream_t[-1] if stream_t else window
                x_start = max(0.0, x_end - window)
                ax_mean.set_xlim(x_start, x_start + window)
            else:
                x_end = stream_t[-1] if stream_t else float(max(1, args.max_points))
                x_start = max(0.0, x_end - float(max(1, args.max_points)) + 1.0)
                ax_mean.set_xlim(x_start, x_start + float(max(1, args.max_points)) - 1.0)

        if got_new_frame and args.mode == "binary":
            fx, sx = compute_fft(fr.samples_g[:, 0], fr.fs)
            fy, sy = compute_fft(fr.samples_g[:, 1], fr.fs)
            fz, sz = compute_fft(fr.samples_g[:, 2], fr.fs)

            draw_fft_bars(ax_fx, fft_bars_x, fx, sx, "#60a5fa")
            draw_fft_bars(ax_fy, fft_bars_y, fy, sy, "#c084fc")
            draw_fft_bars(ax_fz, fft_bars_z, fz, sz, "#f472b6")
            line_fx.set_data([], [])
            line_fy.set_data([], [])
            line_fz.set_data([], [])

            for ax, f, s in ((ax_fx, fx, sx), (ax_fy, fy, sy), (ax_fz, fz, sz)):
                if f.size > 0:
                    ax.set_xlim(0, max(10, np.max(f)))
                    ax.set_ylim(0, args.fft_y_max)
        elif args.mode == "text":
            line_fx.set_data(fs_t, fs_v)
            if fs_t:
                ax_fx.set_xlim(min(fs_t), max(fs_t) + 1.0)
            if fs_v:
                fs_min = min(fs_v)
                fs_max = max(fs_v)
                pad = max(5.0, 0.05 * max(1.0, fs_max - fs_min))
                if fs_max <= fs_min:
                    fs_min -= 5.0
                    fs_max += 5.0
                ax_fx.set_ylim(fs_min - pad, fs_max + pad)
            line_fy.set_data([], [])
            line_fz.set_data([], [])

        ix = stream_x[-1] if stream_x else 0.0
        iy = stream_y[-1] if stream_y else 0.0
        iz = stream_z[-1] if stream_z else 0.0
        if args.mode == "text":
            info.set_text(
                f"mode=text  seq={fr.seq}  n={fr.n}  effective_fs={fr.fs}Hz  "
                f"inst(last)=({ix:.4f}, {iy:.4f}, {iz:.4f})g"
            )
        else:
            uuid_short = fr.uuid_hex[:8] if fr.uuid_hex else "n/a"
            uptime_s = fr.timestamp_ms64 / 1000.0
            info.set_text(
                f"mode=binary v={fr.version} uuid={uuid_short} seq={fr.seq} n={fr.n} fs={fr.fs}Hz range=+/-{fr.range_g}g "
                f"uptime={uptime_s:.3f}s inst=({ix:.4f}, {iy:.4f}, {iz:.4f})g vib={fr.vib:.4f} buffer={len(stream_buffer)}"
            )

        return [line_mx, line_my, line_mz, line_fx, line_fy, line_fz]

    ani = FuncAnimation(fig, update, interval=interval_ms, blit=False, cache_frame_data=False)
    try:
        plt.show()
    finally:
        reader.stop()
        del ani


if __name__ == "__main__":
    main()
