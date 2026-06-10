# Requirement: ESP8266 vibration device optimization without telemetry/data changes

## Context

Repo:
`/Users/ruby/Documents/PlatformIO/Projects/vibration`

Target:
ESP8266 + ADXL345 vibration sensor firmware feeding SGP datacenter via Socket.IO.

Important files:
- `src/main.cpp`
- `src/modules/capture_pipeline.ipp`
- `src/modules/socket_pipeline.ipp`
- `src/modules/adxl_and_parsing.ipp`
- `src/modules/system_services.ipp`
- `src/modules/http_api.ipp`

## Non-negotiable invariants

Optimization must NOT change any value, cadence, schema, packet structure, or config that affects data sent to server.

Preserve exactly:
- ADXL345 full-res ±16g behavior.
- `FFT_SIZE = 1024`.
- Spectrum output: 512 bins per axis.
- Spectrum binary format: `u16le[512]` per axis.
- Spectrum units: RMS acceleration bins in m/s².
- Spectrum events remain 3 separate Socket.IO binary events:
  - `device:telemetry:xspectrum`
  - `device:telemetry:yspectrum`
  - `device:telemetry:zspectrum`
- Do NOT merge XYZ spectrum into one packet.
- Do NOT reduce `bin_count` to 256/128.
- Do NOT reduce FFT size.
- Do NOT decimate/crop/downsample spectrum data.
- Do NOT event-trigger or skip spectrum based on threshold.
- Do NOT add/change `spectrumIntervalMs` or any cadence config that changes when data reaches server.
- Capture interval remains `PERIODIC_CAPTURE_INTERVAL_MS = 5000` unless already configured externally before this work.
- Socket telemetry interval min/default remains `10000ms`.
- `ax/ay/az` remain per-frame RMS m/s² over offset-corrected `frameX/Y/ZBuf[1024]`.
- Telemetry JSON core fields stay same names, same meaning, same units.
- `telemetryUuid` linkage between telemetry and x/y/z spectrum stays compatible.
- Local UI/API/OTA/SoftAP behavior must remain compatible.

Hardware pin map must not change:
- ADXL345 SDA = D6/GPIO12
- ADXL345 SCL = D5/GPIO14
- ADXL345 CS = D1/GPIO5 forced HIGH for I2C mode
- ADXL345 SDO = D2/GPIO4 forced LOW for addr 0x53
- DS18B20 DATA = D7/GPIO13

## Goal

Optimize firmware internals only:
1. Reduce watchdog reset risk.
2. Reduce heap fragmentation.
3. Reduce avoidable CPU spikes.
4. Shorten blocking/lock duration.
5. Preserve every server-visible telemetry/spectrum value, schema, cadence, and packet structure.

This is an internal performance/stability optimization, not a telemetry design change.

## Explicit non-goals / forbidden changes

Do not:
- Replace ESP8266 platform.
- Change hardware pins.
- Change capture interval.
- Change telemetry interval/default/min.
- Add independent spectrum interval.
- Add event-triggered spectrum.
- Reduce spectrum bin count.
- Reduce FFT size.
- Change `bin_hz`, `sample_rate_hz`, `source_sample_count`, `bin_count`, `byte_length`, or `value_scale` except natural runtime values already produced by current code.
- Convert binary spectrum back to JSON numeric arrays.
- Merge XYZ spectrum into one Socket.IO packet.
- Send raw 1024 XYZ samples over Socket.IO by default.
- Reinterpret `ax/ay/az` as instantaneous acceleration.
- Add new fields that require server/UI migration unless explicitly approved later.
- Remove SoftAP fallback or local HTTP UI.
- Break OTA.
- Add large libraries that increase RAM/flash risk.

## Current flow to inspect

### Main loop

Expected shape:
```cpp
loop() {
  networkLoopStep();
  sensorLoopStep();
  updateHeartbeatLed();
  cooperativeDelayMs(2);
}
```

Audit whether any step blocks too long, allocates heap repeatedly, or starves WiFi/WDT.

### Sensor capture

`captureFrame1024()` currently:
- waits FIFO entries
- reads 1024 XYZ samples via I2C
- computes raw means
- optional calibration stability stats
- applies offsets into `frameX/Y/ZBuf`
- computes RMS per axis
- updates latest frame state

Allowed optimization scope:
- reduce lock duration
- add/yield safely outside inconsistent locked state
- reduce repeated passes only if output values remain equivalent
- improve implementation efficiency without changing sample count/cadence/meaning

Not allowed:
- change sample count
- change capture interval
- change RMS formula/units/meaning
- change calibration thresholds/behavior unless separately approved

### Spectrum

`processSocketSpectrumTransfer()` currently:
- sends one enabled axis per call
- computes FFT for current axis
- sends one binary Socket.IO packet
- advances axis index

Keep this architecture exactly server-visible:
- one axis per packet
- 512 bins per axis
- same event names
- same metadata schema
- same binary payload length
- same RMS m/s² semantics

Allowed optimization scope:
- add WDT-safe yield points inside long FFT work
- avoid repeated Hann/window trig if RAM safe and numeric output equivalent
- reduce avoidable String/heap allocation in packet construction while producing identical JSON schema
- reduce unnecessary memset/CPU work if buffers are fully overwritten before use

Not allowed:
- reduce bins
- reduce FFT size
- throttle cadence
- threshold-trigger send
- skip spectrum when current config would send it
- merge packets

### Network/service

`networkLoopStep()` currently:
- handles HTTP twice per loop
- maintain WiFi
- update temperature
- socketIO.loop/connect/heartbeat/telemetry/metadata/spectrum
- OTA command processing

Allowed optimization scope:
- reduce heap fragmentation in hot-path JSON/header construction
- keep reconnect/HTTP/OTA behavior compatible
- preserve existing send cadence and schema

Not allowed:
- change server-visible intervals/cadence
- disable metadata/heartbeat/telemetry by default
- alter OTA protocol behavior

## Required investigation output

Before code changes, produce/update audit report:
`/Users/ruby/Documents/PlatformIO/Projects/vibration/DEVICE_OPTIMIZATION_AUDIT.md`

Report must include:
1. Current flow map
   - boot/setup
   - network loop
   - sensor loop
   - capture pipeline
   - telemetry pipeline
   - spectrum pipeline
   - OTA/local UI interactions
2. Load hotspots ranked high/medium/low
   - CPU time
   - heap allocation/fragmentation
   - WDT risk
   - network packet pressure, but only as observation; do not propose reducing transmitted data
3. Exact evidence
   - file path + function + line range
   - why it is costly/risky
4. Proposed changes grouped by risk
   - safe/no server-visible behavior change
   - moderate/internal numeric-equivalence risk
   - rejected/forbidden because server data would change
5. Validation plan
   - build command
   - runtime logs to inspect
   - before/after metrics
   - server payload equivalence checks

Do not implement blind optimizations without the report.

## Allowed candidate optimizations

### A. WDT-safe yield points

Requirement:
- Add/verify `cooperativeYield()` in long loops:
  - capture reading
  - frame conversion/RMS loop
  - calibration variance loop
  - FFT stages
  - binary send sequence if needed
- Do not yield while holding a lock if it can expose inconsistent state.
- Do not change output values, sample count, packet format, or cadence.

Expected benefit:
- fewer watchdog resets
- better WiFi/socket responsiveness during FFT/capture

Acceptance:
- payloads remain schema-compatible
- spectrum and RMS numeric output unchanged within existing float tolerance

### B. Avoid repeated String heap fragmentation

Requirement:
- Identify repeated `String` builds in telemetry, metadata, spectrum header.
- Where safe, replace hot-path packet construction with bounded `char[]` + `snprintf` or reusable static buffers.
- Keep JSON schema exactly compatible.
- Avoid large stack buffers; use small static/global buffers if needed.
- No truncation allowed.

Expected benefit:
- less heap fragmentation
- fewer random resets over long runs

Acceptance:
- same event names
- same JSON keys and units
- same binary payload length
- server still parses all events

### C. Avoid repeated Hann/window trig if RAM safe

Current FFT computes Hann window with `cosf()` each FFT call.

Requirement:
- Evaluate precomputing a static/global Hann window table once at boot or first use.
- Use `float hannWindow[FFT_SIZE]` only if RAM budget remains acceptable.
- If RAM margin is insufficient, do not implement this patch.
- Do not use an approximation that changes spectrum enough to affect analysis.

Expected benefit:
- lower CPU during spectrum FFT

Risk:
- +4096 bytes RAM if `float[1024]`

Acceptance:
- 512-bin spectrum preserved
- peak frequency unchanged
- magnitude difference negligible and documented

### D. Reduce FFT stage overhead without large RAM

Current FFT uses `cosf/sinf` per stage.

Requirement:
- Evaluate cheaper recurrence or minimal constant use only.
- Do not add large twiddle tables unless heap/RAM evidence supports it.
- Do not change FFT size or bin count.

Expected benefit:
- lower CPU during 3-axis spectrum

Acceptance:
- spectrum shape/peaks preserved

### E. Minimize lock duration

Requirement:
- Audit `StateLock` scopes containing 1024-sample loops or heavy math.
- Move heavy computation outside locks when safe.
- Lock only to copy snapshots/update final state.
- No race may corrupt frame buffers used by spectrum.
- Do not change frame selection/seq/uuid behavior.

Expected benefit:
- less blocking between network/sensor state
- lower chance socket/HTTP work stalls behind sensor loops

### F. Strictly avoid useless work only when current behavior already would not send

Requirement:
- Confirm FFT/spectrum only runs when current logic requires it:
  - Socket.IO enabled
  - socket connected
  - telemetry/spectrum flags enabled
  - a fresh frame exists
- If a bug causes compute when no send can happen, fix the bug.
- Do not add new skipping rules.
- Do not skip data that current config/cadence would send.

Expected benefit:
- avoid wasted CPU without data loss

### G. Remove unnecessary buffer clearing if safe

Requirement:
- Review `resetSocketSpectrumTransfer()` and large `memset()` calls.
- Remove only those whose buffers are fully overwritten before read.
- Do not leave stale data in any sent payload.

Expected benefit:
- reduce CPU spikes on reset/disconnect/failure

### H. I2C read efficiency only after proof

Current `adxlReadXYZRaw()` reads 6 bytes per sample, and FIFO status is polled separately.

Requirement:
- Evaluate reading FIFO samples in small bursts only if ADXL345/I2C behavior is verified reliable.
- If not safe, keep current approach.
- Do not risk corrupting sample alignment.
- Do not change sample count, axes, units, or timing semantics.

Expected benefit:
- lower I2C overhead

Risk:
- ADXL345 FIFO/register behavior; must verify with real data

## Forbidden candidate optimizations

These were considered but must NOT be implemented under this requirement because they change server-visible data, cadence, resolution, or analysis fidelity:

### X1. Spectrum decimation/configurable bin count

Forbidden:
- no 256-bin mode
- no 128-bin mode
- no cropped spectrum
- no lower `byte_length`

Reason:
- user needs full spectrum analysis
- changes data sent to server

### X2. Independent `spectrumIntervalMs` / spectrum throttling

Forbidden:
- do not make spectrum less frequent than current telemetry-driven behavior
- do not add config that changes cadence

Reason:
- changes timing/data availability on server

### X3. Event-triggered spectrum

Forbidden:
- no RMS threshold trigger
- no RMS change trigger
- no periodic keepalive substitute

Reason:
- can miss diagnostic spectrum data

### X4. Capture/RMS aggregation that changes fields

Forbidden unless separately approved:
- no reinterpretation of `ax/ay/az`
- no replacing latest-frame RMS with avg/max/p95
- no schema additions required by server

Reason:
- changes telemetry meaning/schema

### X5. FFT size reduction

Forbidden:
- no smaller FFT
- no reduced sample window for spectrum

Reason:
- changes frequency resolution/analysis behavior

## Required diagnostics to add or verify

Add lightweight logs/counters only if missing and only behind a debug flag or rate-limited guard:
- `freeHeap` before/after telemetry and spectrum
- largest heap block if available
- minimum free heap since boot if cheap
- capture duration ms/us
- FFT duration per axis
- socket header length + binary length
- spectrum axis sent/skipped reason, where skip means current logic already would not send
- WDT-risk long operation duration
- sample_count, sample_rate_hz
- telemetry frame seq and spectrum frame seq/uuid

Logs must be rate-limited. No spam.
Diagnostics must not change send cadence or payload schema.

## Acceptance criteria

A valid optimization change must satisfy:

1. PlatformIO build passes:
```bash
cd /Users/ruby/Documents/PlatformIO/Projects/vibration
pio run -e esp8266-ait
```

2. No server-visible data/config change:
- `FFT_SIZE` remains 1024
- `kSocketSpectrumBinCount` remains 512
- `bin_count` remains 512
- binary length remains 1024 bytes per axis
- same x/y/z spectrum event names
- same telemetry cadence behavior
- same capture cadence behavior
- same `ax/ay/az` RMS m/s² meaning
- same JSON core keys/units

3. No memory-risk regressions:
- no large local stack arrays for spectrum/capture packets
- no JSON numeric arrays for spectrum
- no merged XYZ Socket.IO packet
- no repeated unbounded `String +=` for large arrays
- no new large library dependencies

4. Device stability:
- runs with WiFi + Socket.IO + local UI available
- no reset during repeated telemetry/spectrum cycles
- OTA still works
- SoftAP fallback still works

5. Performance evidence:
- before/after heap and timing logs included
- FFT/capture/socket hot-path timing improved or WDT safety improved
- no WDT resets observed in test window

6. Payload equivalence evidence:
- capture one before/after sample of:
  - `device:telemetry`
  - `device:telemetry:xspectrum`
  - `device:telemetry:yspectrum`
  - `device:telemetry:zspectrum`
- verify event names, JSON keys, `bin_count`, `byte_length`, binary length, units
- verify server accepts packets with no migration

## Suggested implementation order

1. Audit only; no firmware code changes.
2. Add timing/heap diagnostics behind debug/rate-limit guard.
3. Add WDT-safe yields outside locks.
4. Reduce hot-path String allocations while preserving exact schema.
5. Remove unnecessary large memset only if buffers are overwritten before read.
6. Minimize `StateLock` duration without changing frame/seq/uuid behavior.
7. Precompute Hann only if RAM budget safe and spectrum numeric equivalence passes.
8. Consider I2C read efficiency only after real-device validation plan.

Do NOT implement forbidden optimizations X1-X5.

## Final deliverables

Produce:

1. Audit markdown:
`/Users/ruby/Documents/PlatformIO/Projects/vibration/DEVICE_OPTIMIZATION_AUDIT.md`

2. If implementing changes:
- list changed files
- build output summary
- before/after metrics
- payload equivalence evidence
- OTA binary path if built

3. No migration note should be needed. If any payload/config/server-visible schema change seems necessary, stop and ask before implementation.

## Important warning

ESP8266 stability is important, but preserving full telemetry/spectrum data for analysis is mandatory. Prefer internal CPU/heap/WDT optimizations only. Do not reduce, skip, throttle, reshape, or reinterpret data sent to the server.
