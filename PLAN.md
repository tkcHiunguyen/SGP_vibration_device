# Vibration Monitor Plan (ESP8266)

## Phase 0 - Foundation (Now)
- [x] Bring up Wi-Fi in `WIFI_AP_STA` mode (STA + AP together).
- [x] Expose basic web UI for runtime status.
- [x] Expose JSON API endpoint for frontend polling.
- [x] Enable OTA firmware update flow.
- [x] Keep code non-blocking so OTA/Web remain responsive.
- [x] Add API `seq/timestamp` and frontend guard to avoid out-of-order UI updates on delayed responses.
- [x] Set AP static IP to `192.168.5.55`.
- [x] Split web UI into `web/index.html` and auto-embed at build time.
- [x] Improve UI layout for pilot dashboard usage.
- [x] Add runtime STA credential update from Web UI.
- [x] Add periodic Wi-Fi scan/reconnect flow (10s interval).
- [x] Add ESP memory telemetry to API/UI (free heap, minimum heap, largest block).
- [x] Add non-blocking heartbeat LED blink to indicate device is alive.
- [x] Add memory usage progress bars (used/free vs total heap) on Web UI.
- [x] Refine heartbeat LED pattern to 100ms pulse / 1s period, with active-low support for C3 boards.

## Phase 1 - Sensor Wiring & Bring-up (Next)
- [ ] Wire GY-521 (MPU6050) with stable power and common GND.
- [ ] Verify I2C scan and sensor identity.
- [ ] Add sensor init health checks and retry strategy.

## Phase 2 - Vibration Pipeline
- [ ] Read accel data at fixed sample interval.
- [ ] Add filtering (LPF / moving average).
- [ ] Compute vibration metrics: RMS, peak, window stats.
- [ ] Publish data via API for real-time web chart.

## Phase 3 - Reliability
- [ ] Add watchdog + fault counters.
- [ ] Add Wi-Fi reconnect and OTA guardrails.
- [ ] Burn-in test (2-4h) with web + OTA active.

## Phase 4 - UI Audit & Redesign (Current)
- [x] Playwright audit baseline on desktop/mobile.
- [x] Remove Wi-Fi scan section from firmware + web.
- [x] Compact typography scale and spacing for dashboard readability.
- [x] Re-layout top cards to 3-column desktop (`System`, `Memory`, `STA Wi-Fi Config`).
- [x] Reduce visual noise (button/badge/panel sizing) while preserving data density.
- [x] Re-audit with Playwright after pass-1 UI refactor.
- [ ] Tune chart labels/legend placement with real sensor data live.
