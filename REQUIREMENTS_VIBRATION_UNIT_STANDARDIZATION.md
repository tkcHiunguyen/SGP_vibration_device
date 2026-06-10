# Requirements: chuẩn hoá đơn vị đo rung ADXL345

Project: `/Users/ruby/Documents/PlatformIO/Projects/vibration`

Mục tiêu: sửa firmware/server contract để dữ liệu rung không bị nhầm đơn vị. Không thay đổi phần cứng, không đổi I2C clock, không đổi ADXL345 ODR trong scope này.

## Constraints

- Không đổi wiring ADXL345.
- Không đổi `I2C_CLOCK_HZ`.
- Không đổi `BW_RATE`/ODR trong task này.
- Không giảm `FFT_SIZE` hiện tại.
- Không đổi `telemetry_uuid`/`telemetryUuid` linkage giữa telemetry và spectrum.
- Không dùng field `vibration` để chứa `g` hoặc `m/s²`.
- `vibration` nếu xuất hiện phải đồng nghĩa với `velocity_rms_mms`, đơn vị `mm/s RMS`.

## Task 1: Sửa nghĩa field `vibration`

### Problem

Firmware hiện đang gửi `vibration` bằng công thức gia tốc, không phải velocity RMS. Server/dashboard có thể hiểu nhầm field này là giá trị ISO/TCVN `mm/s RMS`.

### Required behavior

- `vibration` phải là alias của `velocity_rms_mms`.
- Nếu firmware chưa tính được `velocity_rms_mms` hợp lệ thì không gửi `vibration`, hoặc gửi `vibration: null` nếu schema bắt buộc.
- Không gửi giá trị gia tốc vào `vibration`.
- Thêm field unit rõ ràng:
  - `vibration_unit: "mm/s RMS"` khi `vibration` có giá trị.

### Output contract

```json
{
  "vibration": 4.5,
  "vibration_unit": "mm/s RMS",
  "velocity_rms_mms": 4.5
}
```

### Acceptance

- Search toàn repo: không còn công thức gia tốc gán trực tiếp vào `vibration`.
- `vibration === velocity_rms_mms` trong packet telemetry.
- Server/dashboard không dùng `vibration` nếu thiếu `vibration_unit` hoặc unit khác `mm/s RMS`.

## Task 2: Tính `velocity_rms_mms` đúng từ raw block

### Problem

Không thể suy ra velocity RMS từ một giá trị acceleration RMS nếu không biết phổ/tần số. Firmware đã có raw block 1024 samples và FFT acceleration, nên cần tính velocity RMS theo miền tần số.

### Required algorithm

Input:

- `frameXBuf`, `frameYBuf`, `frameZBuf`: raw/int16 samples đã capture theo block.
- `frameFsHz`: actual sample rate đo được.
- `FFT_SIZE`: hiện tại 1024.
- scale ADXL345 full-res: `scale_mps2_per_lsb = 9.80665 / 256.0` nếu vẫn dùng `256 LSB/g`.

Processing per axis:

1. Convert raw LSB sang `m/s²`:
   ```text
   a[n] = (raw[n] - mean(raw)) * scale_mps2_per_lsb
   ```
2. Bỏ DC/bin 0.
3. FFT acceleration block.
4. Convert từng bin acceleration RMS sang velocity RMS:
   ```text
   freq_hz = bin_index * frameFsHz / FFT_SIZE
   a_rms_bin = acceleration RMS magnitude at bin
   v_rms_bin_mps = a_rms_bin / (2*pi*freq_hz)
   ```
5. Chỉ cộng trong dải hợp lệ:
   ```text
   min_hz = 10
   max_hz = min(1000, 0.45 * frameFsHz)
   ```
   Nếu vẫn chạy I2C/ODR hiện tại, vẫn dùng `frameFsHz` thực tế để giới hạn Nyquist.
6. Axis velocity RMS:
   ```text
   vx_rms_mms = sqrt(sum(v_rms_bin_mps^2)) * 1000
   ```
7. Tổng velocity RMS nên có policy rõ:
   - Option A: `velocity_rms_mms = max(vx, vy, vz)` cho máy quay/motor monitoring.
   - Option B: `velocity_rms_mms = sqrt(vx^2 + vy^2 + vz^2)` cho vector RMS.
   - Chọn một option, ghi metadata `velocity_rms_method`.

### Output contract

```json
{
  "velocity_rms_mms": 4.5,
  "vx_rms_mms": 3.2,
  "vy_rms_mms": 1.1,
  "vz_rms_mms": 4.5,
  "velocity_rms_band_min_hz": 10,
  "velocity_rms_band_max_hz": 1000,
  "velocity_rms_effective_band_max_hz": 1000,
  "velocity_rms_method": "max_axis"
}
```

If actual sample rate cannot support 1000 Hz:

```json
{
  "velocity_rms_band_max_hz": 1000,
  "velocity_rms_effective_band_max_hz": 360,
  "velocity_rms_band_limited": true
}
```

### Acceptance

- DC/gravity không làm tăng `velocity_rms_mms` khi sensor đứng yên.
- Sine test offline đạt sai số nhỏ so với:
  ```text
  vRMS = aRMS / (2*pi*f) * 1000
  ```
- `velocity_rms_mms` không được tính từ scalar acceleration RMS trực tiếp.
- Bin 0 luôn bị bỏ qua.
- Không dùng thành phần trên Nyquist/effective band.

## Task 3: Thêm unit và metadata đầy đủ

### Problem

Packet hiện có nhiều field chưa rõ đơn vị, thiếu metadata kiểm chứng sampling và scale.

### Required telemetry fields

Telemetry packet phải có các field sau khi có frame hợp lệ:

```json
{
  "telemetry_uuid": "...",
  "telemetryUuid": "...",
  "firmware_version": "1.0.x",
  "sample_rate_hz": 3200,
  "actual_sample_rate_hz": 3196.8,
  "sample_count": 1024,
  "range_g": 16,
  "lsb_per_g": 256.0,
  "scale_mps2_per_lsb": 0.038307,
  "dropped_samples": 0,
  "vibration_unit": "mm/s RMS",
  "accel_unit": "m/s2 RMS"
}
```

Acceleration fields:

```json
{
  "accel_rms_mps2": 1.2,
  "ax_rms_mps2": 0.7,
  "ay_rms_mps2": 0.4,
  "az_rms_mps2": 0.9
}
```

Spectrum metadata:

```json
{
  "sample_rate_hz": 3200,
  "actual_sample_rate_hz": 3196.8,
  "source_sample_count": 1024,
  "bin_count": 512,
  "bin_hz": 3.122,
  "magnitude_unit": "m/s2 RMS",
  "value_scale": 256.0,
  "axis": "x"
}
```

### Naming rules

- `ax`, `ay`, `az` legacy fields may remain for compatibility, but new fields must be present:
  - `ax_rms_mps2`
  - `ay_rms_mps2`
  - `az_rms_mps2`
- `sample_rate_hz` may remain, but `actual_sample_rate_hz` must be explicit.
- Prefer snake_case in new fields.
- Keep existing `telemetryUuid` if server depends on it; also add `telemetry_uuid` for normalized contract.

### Acceptance

- Every numeric physical quantity has unit in field name or companion `*_unit` field.
- Server can validate that `vibration` is `mm/s RMS`.
- Packet contains enough metadata to recompute spectrum bin Hz and unit scale.

## Task 4: Thêm sampling/calibration validation logs

### Problem

Firmware hiện chưa log đủ để biết frame có đáng tin hay không: thiếu min/max raw, mean, RMS, sample interval min/max/avg, dropped/overrun.

### Required logs per capture frame

Log compact, không spam quá mức. Ít nhất mỗi frame hoặc mỗi N frame cấu hình được:

```text
[CAP] seq=123 samples=1024 fs=3196.8Hz duration=319.9ms dropped=0 fifo_overrun=0
[CAP] raw_minmax x=-12..18 y=-15..16 z=-20..22 mean_lsb x=0.4 y=-0.2 z=0.7
[CAP] rms_mps2 ax=0.12 ay=0.09 az=0.14 accel=0.21 velocity_mms=1.8
```

Sampling interval stats if timestamp-per-read is implemented:

```text
[CAP] interval_us min=300 avg=312 max=380 jitter_pp=80
```

Calibration logs:

```text
[CAL] offset_lsb x=... y=... z=... stable=true std_lsb x=... y=... z=... peak=...
[CAL] post_rms_mps2 ax=... ay=... az=...
```

### Required counters

- `dropped_samples`: number of expected samples not captured or inferred FIFO loss.
- `fifo_overrun_count`: FIFO overrun events if detectable from ADXL345 status/interrupt source.
- `capture_timeout_count`.
- `i2c_read_error_count`.

If exact dropped samples cannot be known, report:

```json
{
  "dropped_samples": 0,
  "dropped_samples_estimated": true,
  "sampling_warning": "fifo_overrun_not_measured"
}
```

### Acceptance

- Standing-still test after calibration logs low RMS, not ~1g.
- Rotation test logs raw mean moving between axes as gravity direction changes.
- Sampling test logs actual Fs and enough jitter/drop info to reject a bad capture.
- WiFi/socket send must not happen inside the critical sample-read loop.

## Required tests

### Offline sine test

Generate synthetic acceleration sine wave:

```text
Fs = actual sample rate under test
N = 1024
f = 50 Hz, 100 Hz, 300 Hz
aRMS known
expected vRMS_mm_s = aRMS / (2*pi*f) * 1000
```

Acceptance: firmware-equivalent algorithm output within reasonable FFT/window tolerance.

### Standing still

- Run calibration while device is still.
- Capture frame.
- `accel_rms_mps2` small.
- `velocity_rms_mms` small.
- `vibration` equals `velocity_rms_mms`, not acceleration.

### Packet contract

- Server receives `telemetry_uuid`/`telemetryUuid`.
- `vibration_unit == "mm/s RMS"` when `vibration` is present.
- `sample_count`, `actual_sample_rate_hz`, `range_g`, `scale_mps2_per_lsb`, `dropped_samples`, `firmware_version` present.

## Out of scope

- Switching ADXL345 from I2C to SPI.
- Changing ADXL345 ODR/BW_RATE.
- Changing FFT size.
- ISO/TCVN severity thresholds in dashboard.
- Hardware redesign.
