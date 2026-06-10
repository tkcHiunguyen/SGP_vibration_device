# DEVICE OPTIMIZATION AUDIT

Scope: audit-only. No code changed.
Repo: `/Users/ruby/Documents/PlatformIO/Projects/vibration`
Target: ESP8266 + ADXL345 + Socket.IO datacenter.

Hard constraints honored:
- Do not change hardware pins.
- Do not merge XYZ spectrum into 1 socket packet.
- Do not change `ax/ay/az`; remain per-frame RMS m/s².
- Do not edit firmware before this report.

## 1. Current flow map

### Boot/setup

`src/main.cpp:373-415` `setup()`:
1. Serial + heartbeat LED init.
2. `bootMs = millis()`; `buildDeviceUuid()`.
3. `setupWifiApSta()` starts AP+STA behavior.
4. Resolve default device id; store `socketDeviceId`, `metadataFirmwareName` under `StateLock`.
5. Register Socket.IO event handler when enabled.
6. `applySocketConfig(false)`.
7. `setupWebServer()` local HTTP/API/UI.
8. `setupTemperatureSensor()` DS18B20 non-blocking conversion.
9. Log AP/STA/socket info.
10. Wait for transport stability before sensor capture.

Pins from `src/main.cpp:59-62,114`:
- ADXL SDA D6/GPIO12, SCL D5/GPIO14, CS D1/GPIO5 forced HIGH, SDO D2/GPIO4 forced LOW, DS18B20 D7/GPIO13.

### Main loop

`src/main.cpp:417-421` `loop()`:
```cpp
networkLoopStep();
sensorLoopStep();
updateHeartbeatLed();
cooperativeDelayMs(2);
```

### Network loop

`src/modules/capture_pipeline.ipp:450-575` `networkLoopStep()`:
1. `server.handleClient()` at start.
2. Check OTA reboot pending under `StateLock`; call `ESP.restart()` if due.
3. `maintainWifi()`.
4. `updateTemperatureSensor()` unless OTA busy.
5. If Socket.IO enabled:
   - pause socket service while STA disconnected; disconnect + reset spectrum.
   - if STA connected, throttle socket loop interval: 25ms normal, 150ms during recent HTTP UI activity.
   - call `socketIO.loop()` and `ensureSocketConnection()`.
   - send pending command ACK.
   - if connected: heartbeat, telemetry, metadata, spectrum transfer.
6. `processPendingSocketOtaCommand()`.
7. `server.handleClient()` again after socket work.

### Sensor loop

`src/modules/capture_pipeline.ipp:578-653` `sensorLoopStep()`:
1. Skip if OTA busy.
2. If sampling not started:
   - wait for transport ready + stable 3000ms.
   - `setupAdxl345()`.
   - queue startup auto calibration.
3. Periodically `queueAutoCalibrationRequest()`.
4. If calibration request active: `captureFrame1024()`; mark sensor offline on failure.
5. Else if periodic capture due: `captureFrame1024()`; then `finishPeriodicCapture()`.

### Capture pipeline

`src/modules/capture_pipeline.ipp:54-262` `captureFrame1024()`:
1. Poll ADXL FIFO entries until 1024 samples read.
2. Per sample: `adxlReadXYZRaw()` reads 6 bytes by I2C into `xBuf/yBuf/zBuf`.
3. Yield every 64 samples; delay 1ms when FIFO empty.
4. Compute sample rate from elapsed micros.
5. Full pass over 1024 samples: raw means.
6. Optional UART vibration full pass if `ENABLE_UART_FRAME`.
7. If calibration active: full pass variance/std/peak.
8. Under `StateLock`, if no spectrum transfer active: full pass converts offset-corrected samples into `frameX/Y/ZBuf`, computes RMS (`accelXG/YG/ZG`) in g, updates frame seq/state.

### ADXL/I2C

`src/modules/adxl_and_parsing.ipp:21-45`:
- `adxlReadRegs()` does register write + repeated-start + `Wire.requestFrom(len)`.
- `adxlReadXYZRaw()` reads 6 bytes from `REG_DATAX0` per sample.

`src/modules/adxl_and_parsing.ipp:48-54`:
- `adxlFifoEntries()` separately reads `REG_FIFO_STATUS`.

`src/modules/capture_pipeline.ipp:265-306` `setupAdxl345()`:
- Sets pins; `Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN)`; `Wire.setClock(kI2cClockHz)`.
- ADXL: BW_RATE `0x0F` 3200S/s; full-res + range; FIFO stream mode watermark 16; measure mode.

### Telemetry pipeline

`src/modules/capture_pipeline.ipp:543-560`:
- telemetry interval sanitized, default/min 10s.
- sends only if latest frame exists and not already sent.

`src/modules/socket_pipeline.ipp:942-1033` `emitSocketTelemetry()`:
1. Require Socket.IO enabled + connected.
2. `prepareSocketSpectrumTransfer()` may prepare spectrum for same frame/uuid.
3. Build telemetry UUID if needed.
4. `buildSocketTelemetryJson(...)` builds JSON.
5. `socketEmitEvent("device:telemetry", payload)`.
6. Update `lastSocketTelemetryFrameSeqSent`.

`ax/ay/az` semantics: from frame RMS state. Do not reinterpret.

### Spectrum pipeline

Architecture is already staged by axis, not merged.

`src/modules/socket_pipeline.ipp:328-390` `prepareSocketSpectrumTransfer()`:
- Requires at least one spectrum field enabled, frame available, positive sample rate, new frame.
- Under `StateLock`, loops 1024 samples to compute mean X/Y/Z, sets transfer state + telemetry UUID/device id.

`src/modules/socket_pipeline.ipp:441-518` `processSocketSpectrumTransfer()`:
- Requires Socket.IO enabled + connected + active transfer.
- Skips disabled axes.
- For one axis per call: compute FFT magnitudes, build binary placeholder JSON payload, send one binary event, increment axis index.
- When all enabled axes sent: `lastSpectrumFrameSeqSent = socketSpectrumFrameSeq`, reset transfer.

`src/modules/socket_pipeline.ipp:163-249` `computeFftSpectrumMagnitudes()`:
- Per axis:
  - Hann window computed with `cosf()` for every sample.
  - In-place radix-2 FFT over global float arrays.
  - `cosf/sinf()` per FFT stage.
  - Convert positive bins to RMS m/s², quantize to `u16`.

`src/modules/socket_pipeline.ipp:263-286`:
- Separate event names: `device:telemetry:xspectrum`, `yspectrum`, `zspectrum`.

### OTA/local UI interactions

HTTP/UI:
- `networkLoopStep()` calls `server.handleClient()` twice per main loop: `capture_pipeline.ipp:450-451` and `573-575`.
- Status/API JSON uses many Arduino `String` operations in `http_api.ipp`, e.g. `buildStatusJson()` `http_api.ipp:1-220+`.

OTA:
- `networkLoopStep()` defers temp/socket work when OTA busy and processes pending socket OTA command.
- `socket_pipeline.ipp:763-920` `runSocketOtaUpdate()` performs HTTP GET, `Update.write()` chunks, updates OTA progress under lock, yields in loop.

## 2. Load hotspots

### HIGH CPU

1. Spectrum FFT per axis
- Evidence: `socket_pipeline.ipp:163-249` `computeFftSpectrumMagnitudes()`.
- Cost:
  - `cosf()` per sample for Hann window: `181-187`.
  - FFT bit reversal + butterfly loops: `190-236`.
  - `cosf/sinf()` per FFT stage: `208-211`.
  - `hypotf()` per output bin: `241-243`.
- Frequency: up to 3 axes per telemetry frame; currently one axis per socket service call.
- Impact: high CPU bursts; can delay network/HTTP/sensor loop.

2. Capture full-buffer passes
- Evidence: `capture_pipeline.ipp:54-262`.
- Cost:
  - I2C sample loop 1024 reads: `62-103`.
  - mean pass: `116-123`.
  - calibration variance pass: `160-181` when active.
  - conversion/RMS pass: `211-230`.
- Impact: CPU + I2C time every 5s; more during calibration.

3. ADXL per-sample I2C transaction overhead
- Evidence: `adxl_and_parsing.ipp:21-45`, `capture_pipeline.ipp:79-90`.
- Cost: FIFO status read + 1024 separate 6-byte register reads.
- Impact: I2C overhead dominates capture wall time; possible WiFi/WDT starvation if bus slow/noisy.

### HIGH RAM/heap fragmentation

1. Global static RAM pressure
- Evidence: `main.cpp:116-118` raw int16 x/y/z buffers = 6KB; `main.cpp:327-329` frame int16 x/y/z buffers = 6KB; `main.cpp:348-350` spectrum u16 1KB + FFT real/imag floats 8KB when Socket.IO enabled.
- Total visible buffer floor ≈ 21KB excluding Socket.IO/WebServer/WiFi stacks/Strings.
- Impact: ESP8266 heap margin lower; fragmentation more dangerous.

2. Hot-path Arduino `String` packet assembly
- Evidence:
  - spectrum payload `socket_pipeline.ipp:398-438`.
  - event wrapper `socket_pipeline.ipp:521-550`.
  - binary event wrapper `socket_pipeline.ipp:552-591`.
  - telemetry send path `socket_pipeline.ipp:991-1013`.
  - metadata payload `socket_pipeline.ipp:1036-1105`.
  - HTTP status JSON `http_api.ipp:120-220+`.
- Cost: repeated reserve/append/free, JSON escaping temporaries, variable sizes.
- Impact: heap fragmentation/reset risk over long runs.

3. `resetSocketSpectrumTransfer()` clears large arrays
- Evidence: `socket_pipeline.ipp:145-159` clears `socketSpectrumAxisValues`, `socketSpectrumFftReal`, `socketSpectrumFftImag`.
- Cost: ~9KB memset on every transfer reset/disconnect/failure.
- Impact: CPU burst; not heap fragmentation, but avoidable work.

### MEDIUM WDT risk

1. Long FFT lacks cooperative yield
- Evidence: `computeFftSpectrumMagnitudes()` `socket_pipeline.ipp:181-247` contains long loops, no `cooperativeYield()`.
- Impact: 1024-point FFT + trig/hypot may block WiFi/WDT on ESP8266.

2. Capture conversion/RMS under lock has no yield
- Evidence: `capture_pipeline.ipp:211-240`; 1024 loop under `StateLock`.
- Impact: lock duration high; no yield; blocks socket/state access. Requirement explicitly flags lock scopes with 1024 loops.

3. `prepareSocketSpectrumTransfer()` mean loop under lock
- Evidence: `socket_pipeline.ipp:343-380`, loop `359-363` under `StateLock`.
- Impact: lock held during 1024-sample sums; blocks capture/network state.

4. OTA is mostly protected
- Evidence: `socket_pipeline.ipp:861-895` chunk loop with `cooperativeDelayMs(1)` and `cooperativeYield()`.
- Risk: moderate only; HTTP GET/connect can still block but streaming loop yields.

### MEDIUM network pressure

1. Spectrum packet volume
- Evidence: `main.cpp:174-176` 3 axes, 512 bins; `socket_pipeline.ipp:507-511` binary length `kSocketSpectrumBinCount * sizeof(uint16_t)` = 1024B per axis + Socket.IO header; 3 events per telemetry frame.
- Impact: network + server/UI/storage pressure. Constraint: do not merge packets.

2. Telemetry interval also drives spectrum cadence
- Evidence: telemetry branch starts `emitSocketTelemetry()` at interval `capture_pipeline.ipp:543-560`; spectrum prepared inside telemetry `socket_pipeline.ipp:947-952`; spectrum transfer runs after telemetry `capture_pipeline.ipp:566`.
- Impact: RMS and spectrum cadence coupled; default 10s can be heavy.

3. HTTP handled twice per loop
- Evidence: `capture_pipeline.ipp:450-451` and `573-575`.
- Benefit: UI responsiveness.
- Cost: extra per-loop service overhead; likely acceptable, but socket work may still make UI bursty.

### LOW/MEDIUM config/service overhead

1. Temperature non-blocking; low risk
- Evidence: `system_services.ipp:48-101` setWaitForConversion(false), request then read after 750ms.

2. Metadata/heartbeat intervals sane
- Evidence: constants `main.cpp:143-147`; sanitized via `socket_pipeline.ipp:15-22`.
- Cost: mostly String JSON, not frequency.

3. Auto calibration enabled every 2min
- Evidence: `main.cpp:168-173`; `capture_pipeline.ipp:386-447`.
- Cost: occasional extra 1024-frame capture + variance pass.
- Benefit: offset accuracy.

## 3. Key exact evidence table

| Rank | Area | File/function/lines | Why costly/risky |
|---|---|---|---|
| High | FFT Hann trig | `src/modules/socket_pipeline.ipp` `computeFftSpectrumMagnitudes()` `181-187` | `cosf()` 1024x per axis, repeated each spectrum |
| High | FFT stage trig | same `208-211` | `cosf/sinf()` per stage; less severe than Hann but avoidable |
| High | FFT loops no yield | same `190-247` | long CPU burst; WDT/WiFi starvation risk |
| High | I2C sample loop | `src/modules/capture_pipeline.ipp` `captureFrame1024()` `62-103`; `adxl_and_parsing.ipp` `21-45` | FIFO poll + 1024 per-sample I2C reads |
| High | RMS conversion under lock | `capture_pipeline.ipp` `211-240` | 1024 loop + `lroundf` + `sqrtf` while holding `StateLock` |
| Medium | Calibration pass | `capture_pipeline.ipp` `160-181` | extra 1024 loop + `fabsf/sqrtf` when calibration active |
| Medium | Spectrum prep under lock | `socket_pipeline.ipp` `343-380`, loop `359-363` | 1024 mean loop while locked |
| High heap | Static buffers | `main.cpp` `116-118`, `327-350` | ~21KB static/global buffers before libs |
| High heap | Socket Strings | `socket_pipeline.ipp` `398-438`, `521-591`, `991-1013`, `1036-1105` | repeated heap allocation/fragmentation |
| Medium net | 3 binary spectrum events | `socket_pipeline.ipp` `263-286`, `507-511`; `main.cpp` `174-176` | 3x ~1KB binary + header per telemetry frame |
| Medium net | coupled RMS/spectrum cadence | `capture_pipeline.ipp` `543-566`; `socket_pipeline.ipp` `947-952` | spectrum prepared whenever telemetry sent if spectrum enabled |
| Low | local UI JSON String | `http_api.ipp` `1-220+` | heavy only when UI/API polled; not continuous |
| Good | OTA yield | `socket_pipeline.ipp` `861-895` | chunked write yields; acceptable |
| Good | temp non-blocking | `system_services.ipp` `48-101` | no 750ms blocking wait |

## 4. Proposed changes by risk

### Safe / no external behavior change

1. Add cooperative yields inside FFT loops.
- Add `cooperativeYield()` between FFT stages or every N butterfly groups.
- Do not yield while holding `StateLock`.
- Benefit: lower WDT/WiFi starvation risk.
- Behavior: spectrum values unchanged except timing.

2. Move 1024-sample RMS conversion out of `StateLock`.
- Current lock covers `frameX/Y/ZBuf` write + RMS sum `capture_pipeline.ipp:211-240`.
- Safer minimal version: compute temp corrected buffers/sums outside lock, then lock only to copy/update if `!socketSpectrumTransferActive` still true.
- Caveat: extra temp buffers would add RAM; alternative two-phase lock/copy needs careful race handling.
- Benefit: shorter state lock; less network blocking.

3. Move `prepareSocketSpectrumTransfer()` mean calculation out of `StateLock` or reuse known zero-mean.
- Current frame buffers are already offset-corrected; mean likely near zero. But preserving exact semantics: copy/snapshot metadata under lock, compute means outside if frame stable. Need race guard via frame seq check before marking active.
- Benefit: shorter lock.

4. Replace hot socket `String` wrappers with fixed char buffers where bounded.
- Candidates:
  - `buildSocketSpectrumAxisPayload()` fixed payload <512 bytes.
  - `socketEmitEvent()` wrapper can use preallocated/static char if payload bounded; or keep payload JSON String but avoid extra wrapper fragmentation if library supports const char.
  - heartbeat already char payload but converts to String at `socket_pipeline.ipp:609`.
- Must keep JSON schema exactly.
- Acceptance: server parses all event types; log lengths.

5. Avoid clearing FFT arrays in `resetSocketSpectrumTransfer()`.
- `socket_pipeline.ipp:145-159` clears large arrays. FFT function overwrites used slots before reading. Axis values overwritten/zero-filled by compute.
- Remove memset for FFT real/imag if proven fully overwritten every compute.
- Benefit: less CPU on disconnect/reset/failure.
- Risk: low if reviewed carefully.

6. Add runtime timing/heap logs behind compile-time flag.
- Measure capture ms, FFT axis ms, send ms, min free heap/largest block.
- Default off or low frequency.
- Benefit: validation without behavior change.

### Moderate / configurable behavior but compatible defaults

1. Add separate `spectrumIntervalMs`, default equal to telemetry interval or 30s if user accepts.
- Requirement suggests default >= telemetry interval.
- Preserves RMS telemetry cadence; reduces CPU/network when configured.
- Needs EEPROM/API/server/UI update if runtime configurable.

2. Add configurable spectrum bin count: 512 default, optional 256/128.
- Must keep default 512.
- Must set payload `bin_count` and binary length correctly.
- Could still compute 1024 FFT then send fewer bins: saves network only.
- To save CPU, need lower FFT size/window path; higher risk.

3. Precompute Hann window.
- `float[1024]` adds 4096B RAM.
- CPU win: removes 1024 `cosf()` per axis.
- RAM tradeoff meaningful on ESP8266 with existing ~21KB buffers.
- Alternative fixed-point/window-lite or compute table in existing FFT real buffer once per boot not viable because FFT real overwritten.

4. Twiddle recurrence/table improvements.
- Current already uses per-stage `cosf/sinf` then iterative recurrence per butterfly. Only 10 stages for 1024, so benefit lower than Hann table.
- Full twiddle table costs RAM; not first patch.

5. Event-triggered spectrum.
- Configurable, disabled by default.
- Send spectrum only on RMS threshold/change + periodic keepalive.
- Good load reduction; needs field tuning.

6. Rolling RMS aggregates as new fields only.
- Do not change `ax/ay/az` meaning.
- Add optional `rms_avg_*`, `rms_max_*` if needed.
- More monitoring value than load reduction.

### Risky / needs field validation

1. ADXL FIFO multi-sample burst read.
- Potential benefit: lower I2C overhead.
- Risk: ADXL345 FIFO/register behavior/sample alignment. Must verify against known vibration input and axis continuity.
- Do not implement blind.

2. Reducing capture rate or FFT size by default.
- Changes diagnostic fidelity/server expectations.
- Only via explicit config.

3. Sharing/removing raw/frame buffers to reduce RAM.
- Potential RAM win 6KB+.
- Risk: capture/spectrum race and UI/API frame consistency.
- Needs design + soak test.

4. Changing Socket.IO binary send sequencing.
- Do not merge XYZ.
- Any packet scheduling/spacing changes require long-run Socket.IO stability test.

## 5. Validation plan

### Build

From repo root:
```bash
cd /Users/ruby/Documents/PlatformIO/Projects/vibration
pio run -e esp8266-ait
```


### Runtime logs to inspect

Add/enable temporary low-rate logs for before/after:
- Boot free heap + largest block.
- Capture:
  - capture total ms.
  - sample rate `frameFsHz`.
  - failure/timeout logs already exist at `capture_pipeline.ipp:66-76`, slow log `107-113`.
- FFT/spectrum:
  - per-axis compute ms.
  - binary send ms.
  - payload/header bytes.
  - free heap/largest block before/after send.
- Socket:
  - disconnect suppress count.
  - reconnect events.
  - telemetry bytes `socket_pipeline.ipp:1025` already logs.
  - spectrum sent log `socket_pipeline.ipp:465` already logs.
- WDT/reset:
  - reset reason via status API (`http_api.ipp:16`, `157`).

### Metrics to compare

Before vs after, same device/server/config:
- `free_heap`, `largest_heap_block` idle after 10min/1h/overnight.
- Capture duration p50/p95/max.
- FFT axis duration p50/p95/max.
- Socket disconnect count/hour.
- WDT/reset count and reset reason.
- Telemetry interval stability; missed frame count.
- Spectrum event parse success server-side.
- Spectrum numeric regression:
  - peak frequency within 1 bin for stable test signal.
  - magnitude tolerance small for safe changes; exact/near-exact for yield/String-only changes.
- `ax/ay/az` RMS m/s² unchanged for same frame within float tolerance.
- Local UI/API responsive during spectrum send and OTA.

### Functional acceptance

- Hardware pins unchanged.
- Socket events still separate:
  - `device:telemetry:xspectrum`
  - `device:telemetry:yspectrum`
  - `device:telemetry:zspectrum`
- `bin_count` matches binary length.
- `ax/ay/az` remain RMS m/s².
- OTA still downloads/writes/reboots.
- SoftAP fallback/local HTTP UI still works.

## 6. Recommended smallest patch order

Priority: reduce ESP8266 load/stability risk first, minimal behavior change.

1. Add WDT-safe yields in FFT.
- Smallest high-impact safety patch.
- No schema/semantics change.

2. Remove unnecessary large memset in `resetSocketSpectrumTransfer()` after proving FFT buffers fully overwritten.
- Tiny CPU win during disconnect/reset/failures.

3. Replace spectrum payload/header hot `String` assembly with bounded `char[]`/`snprintf`.
- Target `buildSocketSpectrumAxisPayload()` first because schema fixed and bounded.
- Then heartbeat wrapper if easy.

4. Shorten `StateLock` scopes with 1024 loops.
- First `prepareSocketSpectrumTransfer()` mean loop.
- Then capture RMS conversion lock. More careful due frame buffer race.

5. Add optional `spectrumIntervalMs` with default preserving existing behavior unless user chooses lower load.
- Biggest real CPU/network reduction if set to 30s/60s.
- Requires config/API persistence planning.

6. Evaluate Hann precompute only after measuring heap margin.
- If largest heap block remains healthy, test `float hannWindow[1024]`.
- If heap tight, skip or use lower-RAM approximation.

7. Consider configurable bin count/event-triggered spectrum.
- Useful for field deployment, but schema/config/UI/server validation needed.

8. Defer I2C burst/FIFO redesign.
- Highest low-level risk; only after stable baseline and real-sensor validation.
