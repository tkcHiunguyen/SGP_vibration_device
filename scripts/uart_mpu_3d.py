#!/usr/bin/env python3
"""
Realtime MPU6050 UART visualizer (3D cube)

Reads serial lines from ESP8266 like:
[MPU] acc_g=(ax, ay, az) gyro_dps=(gx, gy, gz) temp=27.40C vib=0.123

Then estimates orientation with a complementary filter and renders a 3D cube.

Usage:
  python scripts/uart_mpu_3d.py --port /dev/cu.usbmodem143201 --baud 115200
"""

from __future__ import annotations

import argparse
import math
import queue
import re
import threading
import time
from dataclasses import dataclass

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation

try:
    import serial
except ImportError as exc:  # pragma: no cover
    raise SystemExit(
        "Missing dependency: pyserial\n"
        "Install with: pip install pyserial matplotlib numpy"
    ) from exc


MPU_PATTERN = re.compile(
    r"acc_g=\(\s*([-+]?\d*\.?\d+)\s*,\s*([-+]?\d*\.?\d+)\s*,\s*([-+]?\d*\.?\d+)\s*\)"
    r"\s+gyro_dps=\(\s*([-+]?\d*\.?\d+)\s*,\s*([-+]?\d*\.?\d+)\s*,\s*([-+]?\d*\.?\d+)\s*\)"
    r"\s+temp=\s*([-+]?\d*\.?\d+)C\s+vib=\s*([-+]?\d*\.?\d+)"
)


@dataclass
class MpuSample:
    t: float
    ax: float
    ay: float
    az: float
    gx: float
    gy: float
    gz: float
    temp: float
    vib: float


class OrientationEstimator:
    def __init__(self, alpha: float = 0.98) -> None:
        self.alpha = alpha
        self.roll = 0.0
        self.pitch = 0.0
        self.yaw = 0.0
        self.last_t: float | None = None

    def update(self, s: MpuSample) -> tuple[float, float, float]:
        if self.last_t is None:
            self.last_t = s.t
            return self.roll, self.pitch, self.yaw

        dt = max(1e-3, min(0.1, s.t - self.last_t))
        self.last_t = s.t

        roll_gyro = self.roll + s.gx * dt
        pitch_gyro = self.pitch + s.gy * dt
        yaw_gyro = self.yaw + s.gz * dt

        roll_acc = math.degrees(math.atan2(s.ay, s.az))
        pitch_acc = math.degrees(math.atan2(-s.ax, math.sqrt(s.ay * s.ay + s.az * s.az)))

        self.roll = self.alpha * roll_gyro + (1.0 - self.alpha) * roll_acc
        self.pitch = self.alpha * pitch_gyro + (1.0 - self.alpha) * pitch_acc
        self.yaw = yaw_gyro

        if self.yaw > 180.0:
            self.yaw -= 360.0
        elif self.yaw < -180.0:
            self.yaw += 360.0

        return self.roll, self.pitch, self.yaw


def parse_sample(line: str) -> MpuSample | None:
    m = MPU_PATTERN.search(line)
    if not m:
        return None

    vals = [float(x) for x in m.groups()]
    return MpuSample(
        t=time.perf_counter(),
        ax=vals[0],
        ay=vals[1],
        az=vals[2],
        gx=vals[3],
        gy=vals[4],
        gz=vals[5],
        temp=vals[6],
        vib=vals[7],
    )


def rotation_matrix(roll_deg: float, pitch_deg: float, yaw_deg: float) -> np.ndarray:
    r = math.radians(roll_deg)
    p = math.radians(pitch_deg)
    y = math.radians(yaw_deg)

    cr, sr = math.cos(r), math.sin(r)
    cp, sp = math.cos(p), math.sin(p)
    cy, sy = math.cos(y), math.sin(y)

    rx = np.array([[1, 0, 0], [0, cr, -sr], [0, sr, cr]])
    ry = np.array([[cp, 0, sp], [0, 1, 0], [-sp, 0, cp]])
    rz = np.array([[cy, -sy, 0], [sy, cy, 0], [0, 0, 1]])
    return rz @ ry @ rx


class SerialReader(threading.Thread):
    def __init__(self, port: str, baud: int, out_q: queue.Queue[MpuSample]) -> None:
        super().__init__(daemon=True)
        self.port = port
        self.baud = baud
        self.out_q = out_q
        self._stop = threading.Event()

    def run(self) -> None:  # pragma: no cover
        try:
            with serial.Serial(self.port, self.baud, timeout=1) as ser:
                print(f"[UART] Connected: {self.port} @ {self.baud}")
                while not self._stop.is_set():
                    raw = ser.readline()
                    if not raw:
                        continue
                    line = raw.decode(errors="ignore").strip()
                    sample = parse_sample(line)
                    if sample is not None:
                        self.out_q.put(sample)
        except serial.SerialException as e:
            print(f"[UART] Error: {e}")

    def stop(self) -> None:
        self._stop.set()


def main() -> None:
    parser = argparse.ArgumentParser(description="Visualize MPU6050 from ESP8266 UART in 3D")
    parser.add_argument("--port", required=True, help="Serial port, e.g. /dev/cu.usbmodem143201 or COM5")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--alpha", type=float, default=0.98, help="Complementary filter alpha")
    args = parser.parse_args()

    q: queue.Queue[MpuSample] = queue.Queue(maxsize=500)
    reader = SerialReader(args.port, args.baud, q)
    reader.start()

    estimator = OrientationEstimator(alpha=args.alpha)

    fig = plt.figure("ESP8266 MPU6050 3D")
    ax = fig.add_subplot(111, projection="3d")
    ax.set_xlim(-1.5, 1.5)
    ax.set_ylim(-1.5, 1.5)
    ax.set_zlim(-1.5, 1.5)
    ax.set_xlabel("X")
    ax.set_ylabel("Y")
    ax.set_zlabel("Z")
    ax.set_box_aspect((1, 1, 1))

    cube = np.array(
        [
            [-0.5, -0.5, -0.5],
            [0.5, -0.5, -0.5],
            [0.5, 0.5, -0.5],
            [-0.5, 0.5, -0.5],
            [-0.5, -0.5, 0.5],
            [0.5, -0.5, 0.5],
            [0.5, 0.5, 0.5],
            [-0.5, 0.5, 0.5],
        ]
    )

    edges = [
        (0, 1), (1, 2), (2, 3), (3, 0),
        (4, 5), (5, 6), (6, 7), (7, 4),
        (0, 4), (1, 5), (2, 6), (3, 7),
    ]

    lines = [ax.plot([], [], [], color="#22d3ee", lw=2)[0] for _ in edges]
    info = ax.text2D(0.02, 0.95, "Waiting for data...", transform=ax.transAxes)


    state = {
        "roll": 0.0,
        "pitch": 0.0,
        "yaw": 0.0,
        "temp": 0.0,
        "vib": 0.0,
        "last": None,
    }

    def update(_frame: int):
        updated = False
        while True:
            try:
                s = q.get_nowait()
            except queue.Empty:
                break
            state["roll"], state["pitch"], state["yaw"] = estimator.update(s)
            state["temp"] = s.temp
            state["vib"] = s.vib
            state["last"] = s
            updated = True

        if not updated and state["last"] is None:
            return lines

        rmat = rotation_matrix(state["roll"], state["pitch"], state["yaw"])
        rot = cube @ rmat.T

        for idx, (a, b) in enumerate(edges):
            xs = [rot[a, 0], rot[b, 0]]
            ys = [rot[a, 1], rot[b, 1]]
            zs = [rot[a, 2], rot[b, 2]]
            lines[idx].set_data(xs, ys)
            lines[idx].set_3d_properties(zs)

        info.set_text(
            f"roll={state['roll']:.1f}°  pitch={state['pitch']:.1f}°  yaw={state['yaw']:.1f}°\n"
            f"temp={state['temp']:.2f}°C  vib={state['vib']:.3f}"
        )
        return lines

    ani = FuncAnimation(fig, update, interval=33, blit=False, cache_frame_data=False)

    try:
        plt.show()
    finally:
        reader.stop()
        del ani


if __name__ == "__main__":
    main()
