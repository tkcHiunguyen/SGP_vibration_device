#pragma once

// Auto-generated from web/index.html + web/style.css + web/app.js by scripts/embed_web.py
static const char kWebPage[] PROGMEM = R"WEB_HTML(
<!doctype html>
<html lang="vi">

<head>
  <meta charset="utf-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1" />
  <title>ESP8266 ADXL345 Monitor</title>
  <style id="inlineCssSlot">
    :root {
  --bg: #070d1a;
  --bg-top: #0b1630;
  --surface: #0e1a31;
  --surface-2: #0a1428;
  --line: #23416b;
  --line-soft: rgba(130, 168, 224, 0.2);
  --text: #e8f1ff;
  --muted: #97adcf;
  --title: #f4f8ff;
  --accent: #78bbff;
  --accent-2: #75e1d3;
  --ok: #41d08f;
  --warn: #f2b15f;
  --bad: #ff8b73;
  --x: #63c9ff;
  --y: #75e08f;
  --z: #ffc06e;
  --t: #ff9e7c;
  --radius: 14px;
  --radius-sm: 9px;
  --hover-border: rgba(144, 197, 255, 0.55);
  --hover-shadow: 0 14px 28px rgba(3, 10, 22, 0.34);
  --hover-glow: 0 0 0 1px rgba(109, 177, 255, 0.2), 0 10px 26px rgba(70, 132, 226, 0.2);
  --btn-primary-from: #5ea6ff;
  --btn-primary-to: #80c2ff;
  --btn-primary-border: rgba(136, 188, 255, 0.62);
  --btn-primary-shadow: 0 10px 20px rgba(33, 83, 156, 0.34);
  --btn-ghost-border: rgba(130, 178, 242, 0.46);
  --btn-ghost-bg-top: rgba(16, 29, 51, 0.96);
  --btn-ghost-bg-bottom: rgba(10, 20, 37, 0.96);
  --btn-data-from: rgba(123, 204, 247, 0.35);
  --btn-data-to: rgba(104, 229, 204, 0.28);
}

* {
  box-sizing: border-box;
}

html,
body {
  margin: 0;
  min-height: 100%;
}

body {
  background:
    radial-gradient(980px 420px at 12% -16%, rgba(76, 140, 255, 0.2), transparent 72%),
    radial-gradient(820px 360px at 88% -24%, rgba(117, 225, 211, 0.08), transparent 72%),
    linear-gradient(180deg, var(--bg-top), var(--bg));
  color: var(--text);
  font-family: "IBM Plex Sans", "Segoe UI", system-ui, sans-serif;
  font-size: 14px;
  line-height: 1.4;
}

.shell {
  max-width: 1500px;
  margin: 0 auto;
  padding: 12px 12px 18px;
}

.topbar {
  display: flex;
  align-items: flex-end;
  justify-content: space-between;
  gap: 12px;
  margin-bottom: 12px;
  padding: 0 2px;
}

.eyebrow {
  margin: 0 0 4px;
  color: var(--accent-2);
  text-transform: uppercase;
  letter-spacing: 0.13em;
  font-size: 10px;
  font-weight: 700;
}

h1 {
  margin: 0;
  color: var(--title);
  font-size: clamp(1.08rem, 1.9vw, 1.95rem);
  line-height: 1.1;
  letter-spacing: -0.02em;
}

.live-pill {
  display: inline-flex;
  align-items: center;
  gap: 8px;
  padding: 6px 11px;
  border: 1px solid var(--line);
  border-radius: 999px;
  background: rgba(10, 20, 39, 0.84);
  white-space: nowrap;
  font-size: 12px;
  font-weight: 600;
  color: #dce7fa;
  transition: border-color 160ms ease, box-shadow 180ms ease, transform 160ms ease;
}

.live-dot {
  width: 8px;
  height: 8px;
  border-radius: 50%;
  background: var(--ok);
  box-shadow: 0 0 0 4px rgba(65, 208, 143, 0.14);
}

.live-dot.error {
  background: var(--warn);
  box-shadow: 0 0 0 4px rgba(242, 177, 95, 0.14);
}

.layout {
  display: grid;
  gap: 12px;
}

.top-grid {
  display: grid;
  grid-template-columns: repeat(12, minmax(0, 1fr));
  gap: 12px;
  align-items: stretch;
}

.panel {
  background: linear-gradient(165deg, rgba(19, 34, 60, 0.98), rgba(10, 20, 39, 0.98));
  border: 1px solid var(--line);
  border-radius: var(--radius);
  padding: 10px;
  min-width: 0;
  box-shadow: 0 10px 24px rgba(0, 0, 0, 0.22), inset 0 1px 0 rgba(184, 209, 251, 0.05);
  transition:
    border-color 170ms ease,
    box-shadow 200ms ease,
    background 200ms ease;
}

.panel-wide {
  grid-column: 1 / -1;
}

.panel-terminal {
  min-height: 210px;
}

.terminal-log {
  margin: 0;
  min-height: 170px;
  max-height: 280px;
  overflow: auto;
  padding: 10px 12px;
  border-radius: 10px;
  border: 1px solid rgba(128, 164, 216, 0.28);
  background: linear-gradient(180deg, rgba(6, 12, 24, 0.96), rgba(4, 9, 18, 0.96));
  color: #cfe0ff;
  font-family: "IBM Plex Mono", "Fira Code", "SFMono-Regular", monospace;
  font-size: 11px;
  line-height: 1.4;
  white-space: pre-wrap;
  word-break: break-word;
}

.ops-panel,
.panel-system,
.panel-memory {
  min-height: 100%;
  position: relative;
  overflow: hidden;
}

.ops-panel {
  grid-column: span 4;
}

.panel-system {
  grid-column: span 5;
}

.panel-memory {
  grid-column: span 3;
}

.ops-panel::before,
.panel-system::before,
.panel-memory::before {
  content: "";
  position: absolute;
  left: 0;
  right: 0;
  top: 0;
  height: 2px;
  pointer-events: none;
}

.ops-panel::before {
  background: linear-gradient(90deg, #77e3d0, #65b8ff 72%);
}

.panel-system::before {
  background: linear-gradient(90deg, #8cb4ff, #5f9bff 72%);
}

.panel-memory::before {
  background: linear-gradient(90deg, #ffcf7b, #ffad62 72%);
}

.ops-panel,
.panel-system,
.panel-memory {
  display: flex;
  flex-direction: column;
}

.panel-temp {
  grid-column: 1 / -1;
}

.panel-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  margin-bottom: 7px;
  padding-bottom: 7px;
  border-bottom: 1px solid rgba(128, 164, 216, 0.2);
}

.panel h2 {
  margin: 0;
  font-size: 13px;
  font-weight: 700;
  letter-spacing: 0.04em;
  text-transform: uppercase;
}

.action-row {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  flex-wrap: wrap;
}

.facts,
.mini-grid {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 6px;
}

.ops-grid {
  grid-template-columns: repeat(2, minmax(0, 1fr));
}

.ops-panel .mini-grid > div {
  min-height: 40px;
}

.ops-panel .mini-grid span {
  font-size: 9.5px;
  letter-spacing: 0.09em;
}

.ops-panel .mini-grid strong {
  font-size: 13px;
}

.ops-panel #captureStatus {
  display: none;
}

.system-config {
  margin-top: 8px;
  padding-top: 8px;
  border-top: 1px dashed var(--line-soft);
}

.system-config .panel-head {
  margin-bottom: 6px;
}

.config-panels {
  display: grid;
  grid-template-columns: minmax(0, 0.75fr) minmax(0, 1.25fr);
  gap: 8px;
}

.config-block {
  border: 1px solid var(--line-soft);
  border-radius: var(--radius-sm);
  background: linear-gradient(180deg, rgba(8, 16, 30, 0.88), rgba(7, 14, 27, 0.92));
  padding: 8px;
  transition:
    transform 160ms ease,
    border-color 160ms ease,
    box-shadow 180ms ease;
}

.config-block .panel-head {
  margin-bottom: 7px;
}

.sta-form-inline {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 6px;
}

.sta-form-inline button {
  grid-column: 1 / -1;
}

.socket-form-inline {
  display: grid;
  grid-template-columns: minmax(0, 1fr) minmax(0, 120px);
  gap: 6px;
}

.socket-form-inline button {
  grid-column: 1 / -1;
}

.config-block-ota {
  margin-top: 8px;
}

.ota-form {
  display: grid;
  gap: 6px;
}

.ota-actions {
  display: grid;
  grid-template-columns: minmax(0, 1fr) auto;
  gap: 6px;
  align-items: center;
}

.ota-actions button {
  width: auto;
  min-width: 170px;
}

.ota-bytes-inline {
  min-height: 38px;
  min-width: 190px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 8px;
  padding: 6px 10px;
  border: 1px solid rgba(124, 166, 225, 0.3);
  border-radius: var(--radius-sm);
  background: linear-gradient(180deg, rgba(7, 15, 29, 0.85), rgba(7, 14, 26, 0.92));
}

.ota-bytes-inline span {
  color: var(--muted);
  text-transform: uppercase;
  letter-spacing: 0.12em;
  font-size: 10px;
}

.ota-progress {
  margin-top: 7px;
  height: 10px;
}

.ota-progress-fill {
  width: 0;
  background: linear-gradient(90deg, #67b7ff, #68dfcf);
}

.config-block h2 {
  margin: 0 0 7px;
  font-size: 11px;
  color: var(--muted);
  letter-spacing: 0.12em;
  text-transform: uppercase;
  font-weight: 600;
}

.fact,
.mini-grid > div,
.meter-card {
  border: 1px solid var(--line-soft);
  border-radius: var(--radius-sm);
  background: linear-gradient(180deg, rgba(7, 15, 29, 0.9), rgba(8, 14, 26, 0.94));
  transition:
    transform 150ms ease,
    border-color 150ms ease,
    box-shadow 180ms ease,
    background 180ms ease;
}

.fact,
.mini-grid > div {
  padding: 6px 8px;
}

.fact span,
.mini-grid span,
.meter-head span,
.chart-meta,
.legend,
.status-line {
  color: var(--muted);
}

.fact span,
.mini-grid span {
  display: block;
  margin-bottom: 2px;
  font-size: 9px;
  text-transform: uppercase;
  letter-spacing: 0.08em;
  line-height: 1.2;
}

.fact strong,
.mini-grid strong,
.meter-head strong {
  display: block;
  color: #edf4ff;
  font-size: 11.5px;
  line-height: 1.25;
  font-weight: 600;
}

.facts .fact {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  min-height: 33px;
}

.facts .fact span {
  margin: 0;
}

.facts .fact strong {
  display: inline-flex;
  align-items: center;
  justify-content: flex-end;
  margin-left: auto;
  text-align: right;
  max-width: 72%;
  min-width: 0;
}

.facts .fact > span {
  flex: 1;
  min-width: 0;
}

.facts .fact strong.truncate {
  max-width: 68%;
}

.rssi-value {
  display: inline-flex !important;
  align-items: center;
  justify-content: flex-end;
  gap: 7px;
}

.wifi-icon {
  display: inline-flex;
  width: 16px;
  height: 16px;
  align-items: center;
  justify-content: center;
}

.wifi-icon svg {
  width: 16px;
  height: 16px;
}

.wifi-icon .wifi-part {
  fill: none;
  stroke: rgba(143, 163, 198, 0.28);
  stroke-width: 2;
  stroke-linecap: round;
  stroke-linejoin: round;
}

.wifi-icon circle.wifi-part {
  fill: rgba(143, 163, 198, 0.28);
  stroke: none;
}

.wifi-icon .wifi-part.active {
  stroke: var(--ok);
}

.wifi-icon circle.wifi-part.active {
  fill: var(--ok);
}

.compact-values > div {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  gap: 6px;
}

.compact-values span {
  margin: 0;
}

.compact-values strong {
  text-align: right;
  white-space: normal;
  overflow-wrap: anywhere;
  word-break: break-word;
}

.stack {
  display: grid;
  gap: 7px;
}

.panel-memory .stack {
  height: 100%;
  grid-template-rows: repeat(2, minmax(0, 1fr));
}

.meter-card {
  padding: 7px 8px;
  display: flex;
  flex-direction: column;
  border-color: rgba(120, 156, 211, 0.2);
  background: linear-gradient(180deg, rgba(7, 15, 29, 0.82), rgba(8, 14, 26, 0.88));
}

.meter-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 6px;
}

.meter {
  height: 8px;
  border-radius: 999px;
  background: #09111f;
  border: 1px solid rgba(159, 176, 205, 0.14);
  overflow: hidden;
  margin-bottom: 6px;
}

.panel-memory .mini-grid {
  margin-top: auto;
}

.meter-fill {
  height: 100%;
  width: 0;
  background: linear-gradient(90deg, #56c6ff, #678fff);
  transition: width 180ms ease;
}

.meter-fill.warm {
  background: linear-gradient(90deg, #ffd166, #ff9f1c);
}

input,
button {
  width: 100%;
  border-radius: 8px;
  font-size: 12px;
}

input {
  min-height: 35px;
  padding: 7px 9px;
  border: 1px solid var(--line);
  background: #0b162c;
  color: var(--text);
  transition:
    border-color 150ms ease,
    box-shadow 170ms ease,
    background-color 170ms ease;
}

input::placeholder {
  color: #768eb3;
}

button {
  min-height: 36px;
  padding: 7px 12px;
  border: 1px solid var(--btn-primary-border);
  color: #f4f9ff;
  font-weight: 700;
  letter-spacing: 0.015em;
  cursor: pointer;
  background: linear-gradient(135deg, var(--btn-primary-from), var(--btn-primary-to));
  box-shadow: var(--btn-primary-shadow), inset 0 1px 0 rgba(235, 245, 255, 0.18);
  text-shadow: 0 1px 0 rgba(7, 18, 36, 0.22);
  transition:
    filter 160ms ease,
    background 180ms ease,
    color 160ms ease,
    transform 150ms ease,
    box-shadow 180ms ease,
    border-color 160ms ease;
}

button:hover {
  filter: brightness(1.03);
}

button:focus-visible,
input:focus-visible {
  outline: 2px solid rgba(114, 183, 255, 0.55);
  outline-offset: 1px;
}

button.ghost {
  width: auto;
  min-width: 84px;
  color: #e0ecff;
  border: 1px solid var(--btn-ghost-border);
  background: linear-gradient(180deg, var(--btn-ghost-bg-top), var(--btn-ghost-bg-bottom));
  box-shadow: inset 0 1px 0 rgba(178, 209, 255, 0.12), 0 8px 18px rgba(4, 10, 21, 0.25);
  text-shadow: none;
}

button.data-packages-btn {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  padding-right: 11px;
  border-color: rgba(128, 210, 246, 0.64);
  color: #ddf6ff;
  background:
    linear-gradient(135deg, var(--btn-data-from), var(--btn-data-to)),
    linear-gradient(180deg, rgba(13, 27, 46, 0.96), rgba(9, 18, 33, 0.96));
  box-shadow:
    inset 0 1px 0 rgba(204, 236, 255, 0.18),
    0 10px 24px rgba(7, 17, 34, 0.34),
    0 0 0 1px rgba(108, 191, 240, 0.16);
}

button.data-packages-btn svg {
  width: 14px;
  height: 14px;
  flex: 0 0 14px;
}

button.loading {
  opacity: 0.78;
  cursor: wait;
}

button:disabled {
  cursor: not-allowed;
  filter: saturate(0.65);
  opacity: 0.62;
  transform: none !important;
  box-shadow: none !important;
}

.status-line {
  min-height: 17px;
  margin-top: 6px;
  font-size: 11px;
  line-height: 1.3;
}

.status-line.success {
  color: var(--ok);
}

.status-line.error {
  color: var(--bad);
}

body.modal-open {
  overflow: hidden;
}

.hidden {
  display: none !important;
}

.modal-overlay {
  position: fixed;
  inset: 0;
  z-index: 1200;
  padding: 16px;
  display: flex;
  align-items: center;
  justify-content: center;
  background:
    radial-gradient(980px 420px at 10% -20%, rgba(80, 148, 255, 0.22), transparent 72%),
    radial-gradient(920px 460px at 90% -25%, rgba(117, 225, 211, 0.16), transparent 72%),
    rgba(2, 7, 14, 0.78);
  backdrop-filter: blur(5px);
}

.modal-card {
  width: min(560px, 100%);
  border: 1px solid rgba(120, 168, 230, 0.35);
  border-radius: 16px;
  overflow: hidden;
  background: linear-gradient(165deg, rgba(16, 30, 54, 0.99), rgba(8, 14, 27, 0.99));
  box-shadow: 0 26px 80px rgba(0, 0, 0, 0.48), inset 0 1px 0 rgba(160, 196, 255, 0.16);
  transition: border-color 170ms ease, box-shadow 220ms ease;
}

.modal-card.modal-card-lg {
  width: min(1260px, 96vw);
  max-height: min(92vh, 920px);
  display: flex;
  flex-direction: column;
}

.modal-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  padding: 13px 16px;
  border-top-left-radius: 16px;
  border-top-right-radius: 16px;
  border-bottom: 1px solid rgba(128, 164, 216, 0.26);
  background: linear-gradient(180deg, rgba(28, 49, 84, 0.55), rgba(14, 24, 42, 0.2));
}

.modal-head h2 {
  margin: 0;
  font-size: 14px;
  font-weight: 700;
  letter-spacing: 0.05em;
  text-transform: uppercase;
}

button.modal-close {
  width: 32px;
  min-width: 32px;
  min-height: 32px;
  padding: 0;
  border-radius: 999px;
  border: 1px solid var(--line-soft);
  color: #dce9ff;
  background: rgba(11, 21, 40, 0.9);
  text-shadow: none;
}

.modal-body {
  padding: 14px 16px 16px;
  overflow: auto;
}

.modal-note {
  margin: 0 0 10px;
  font-size: 12px;
  color: var(--muted);
}

.package-grid {
  display: grid;
  gap: 12px;
}

.package-card {
  display: grid;
  grid-template-columns: minmax(0, 0.95fr) minmax(0, 1.05fr);
  gap: 12px;
  border: 1px solid rgba(132, 176, 236, 0.26);
  border-radius: 12px;
  background: linear-gradient(180deg, rgba(11, 21, 39, 0.95), rgba(8, 15, 29, 0.95));
  padding: 12px;
  box-shadow: inset 0 1px 0 rgba(169, 205, 255, 0.1);
  transition:
    transform 160ms ease,
    border-color 160ms ease,
    box-shadow 180ms ease;
}

.package-card.package-card-telemetry {
  border-left: 4px solid #67b7ff;
}

.package-card.package-card-heartbeat {
  border-left: 4px solid #68dfcf;
}

.package-card.package-card-spectrum {
  border-left: 4px solid #9ca9ff;
}

.package-card.package-card-metadata {
  border-left: 4px solid #ffbf70;
}

.package-config {
  display: grid;
  gap: 8px;
  align-content: start;
}

.package-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
}

.package-head h3 {
  margin: 0;
  font-size: 13px;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 0.06em;
  color: #f3f8ff;
}

.toggle-control {
  position: relative;
  display: inline-flex;
  align-items: center;
  gap: 8px;
  font-size: 12px;
  color: #d9e6ff;
  white-space: nowrap;
  cursor: pointer;
  user-select: none;
}

.toggle-control input[type="checkbox"] {
  position: absolute;
  opacity: 0;
  pointer-events: none;
}

.toggle-ui {
  position: relative;
  width: 40px;
  height: 22px;
  border-radius: 999px;
  border: 1px solid rgba(132, 176, 236, 0.5);
  background: rgba(14, 25, 43, 0.9);
  transition:
    background-color 160ms ease,
    border-color 160ms ease,
    box-shadow 160ms ease;
}

.toggle-ui::after {
  content: "";
  position: absolute;
  top: 2px;
  left: 2px;
  width: 16px;
  height: 16px;
  border-radius: 50%;
  background: #d5e7ff;
  box-shadow: 0 1px 6px rgba(4, 9, 16, 0.4);
  transition: transform 170ms ease, background-color 170ms ease;
}

.toggle-control input[type="checkbox"]:checked + .toggle-ui {
  border-color: rgba(97, 223, 194, 0.85);
  background: rgba(37, 132, 113, 0.88);
  box-shadow: 0 0 0 1px rgba(97, 223, 194, 0.28) inset;
}

.toggle-control input[type="checkbox"]:checked + .toggle-ui::after {
  transform: translateX(18px);
  background: #f5fffc;
}

.toggle-control input[type="checkbox"]:focus-visible + .toggle-ui {
  outline: 2px solid rgba(130, 191, 255, 0.88);
  outline-offset: 2px;
}

.toggle-text {
  font-weight: 600;
  letter-spacing: 0.02em;
}

.interval-inline {
  display: flex;
  align-items: center;
  justify-content: flex-start;
  gap: 12px;
  padding: 4px 2px;
}

.interval-inline label {
  font-size: 12px;
  font-weight: 600;
  color: #cfe0fb;
}

.interval-control {
  display: inline-flex;
  align-items: center;
  gap: 8px;
  padding: 4px 8px;
  border: 1px solid rgba(132, 176, 236, 0.3);
  border-radius: 9px;
  background: rgba(8, 16, 30, 0.96);
  transition:
    border-color 150ms ease,
    box-shadow 170ms ease,
    background-color 170ms ease;
}

.interval-control input[type="number"] {
  width: 72px;
  min-height: 28px;
  padding: 3px 6px;
  border: 0;
  background: transparent;
  text-align: right;
  color: #eff6ff;
}

.interval-control input[type="number"]:focus-visible {
  outline: none;
}

.interval-unit {
  font-size: 12px;
  font-weight: 600;
  color: #95add2;
}

.checkbox-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
  gap: 8px 10px;
}

.checkbox-grid label {
  display: flex;
  align-items: flex-start;
  gap: 8px;
  min-height: 32px;
  padding: 6px 8px;
  border: 1px solid rgba(132, 176, 236, 0.24);
  border-radius: 9px;
  background: linear-gradient(180deg, rgba(7, 15, 28, 0.92), rgba(5, 11, 20, 0.92));
  font-size: 11.5px;
  line-height: 1.35;
  min-width: 0;
  transition:
    transform 130ms ease,
    border-color 140ms ease,
    box-shadow 170ms ease,
    background 170ms ease;
}

.checkbox-grid input[type="checkbox"] {
  width: 16px;
  height: 16px;
  min-height: 16px;
  margin: 0;
  accent-color: #6fb8ff;
  margin-top: 2px;
}

.metadata-value-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
  gap: 8px 10px;
}

.metadata-value-grid label {
  display: grid;
  gap: 6px;
  min-width: 0;
  padding: 8px;
  border: 1px solid rgba(132, 176, 236, 0.24);
  border-radius: 9px;
  background: linear-gradient(180deg, rgba(7, 15, 28, 0.92), rgba(5, 11, 20, 0.92));
}

.metadata-value-grid label span {
  font-size: 11px;
  color: #cfe0fb;
}

.metadata-value-grid input[type="text"] {
  width: 100%;
  min-height: 28px;
  padding: 6px 8px;
  border: 1px solid rgba(132, 176, 236, 0.34);
  border-radius: 8px;
  background: rgba(10, 18, 33, 0.92);
  color: #eff6ff;
}

.metadata-value-grid input[type="text"]:focus-visible {
  outline: 2px solid rgba(130, 191, 255, 0.88);
  outline-offset: 1px;
}

.spectrum-axis-name {
  display: inline-flex;
  align-items: center;
  font-weight: 600;
}

.spectrum-label {
  display: flex;
  flex-direction: column;
  gap: 2px;
  min-width: 0;
}

.spectrum-label small {
  color: #99b4dc;
  font-size: 10.5px;
  line-height: 1.3;
  overflow-wrap: anywhere;
}

.spectrum-axis-name.axis-x {
  color: var(--x);
}

.spectrum-axis-name.axis-y {
  color: var(--y);
}

.spectrum-axis-name.axis-z {
  color: var(--z);
}

.package-card.package-card-spectrum .checkbox-grid {
  grid-template-columns: minmax(0, 1fr);
}

.package-card.package-card-spectrum .status-line {
  margin: 0;
  color: #9cb8e0;
  font-size: 11px;
}

.package-example {
  border: 1px solid rgba(130, 168, 224, 0.26);
  border-radius: 9px;
  background: linear-gradient(180deg, rgba(7, 13, 24, 0.95), rgba(4, 9, 17, 0.95));
  overflow: hidden;
  min-height: 188px;
  display: flex;
  flex-direction: column;
  transition:
    transform 150ms ease,
    border-color 150ms ease,
    box-shadow 180ms ease;
}

.example-head {
  display: flex;
  align-items: center;
  justify-content: flex-end;
  padding: 7px 9px;
  border-bottom: 1px solid rgba(130, 168, 224, 0.18);
}

.example-head strong {
  color: #dce9ff;
  font-weight: 600;
  font-size: 12px;
}

.example-json {
  margin: 0;
  min-height: 0;
  max-height: 250px;
  padding: 10px 11px;
  font-family: "JetBrains Mono", "SFMono-Regular", Consolas, monospace;
  font-size: 12px;
  line-height: 1.45;
  color: #c9e8ff;
  white-space: pre-wrap;
  word-break: break-word;
  overflow: auto;
  flex: 1;
}

.package-card input[type="number"] {
  max-width: 100%;
}

.modal-actions {
  display: flex;
  align-items: center;
  justify-content: flex-end;
  gap: 8px;
}

.modal-actions button {
  width: auto;
  min-width: 130px;
}

.badge {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  min-height: 21px;
  padding: 2px 8px;
  border-radius: 999px;
  font-size: 10px;
  font-weight: 700;
  border: 1px solid transparent;
}

.badge.ok {
  color: #bff8dc;
  background: rgba(63, 208, 137, 0.16);
  border-color: rgba(63, 208, 137, 0.26);
}

.badge.bad {
  color: #ffe5bf;
  background: rgba(242, 177, 95, 0.16);
  border-color: rgba(242, 177, 95, 0.26);
}

.mono {
  font-family: "JetBrains Mono", "SFMono-Regular", Consolas, monospace;
}

.truncate {
  overflow: hidden;
  text-overflow: ellipsis;
}

.legend,
.chart-meta {
  display: flex;
  align-items: center;
  gap: 8px;
  flex-wrap: wrap;
  font-size: 11px;
}

.chart-meta {
  justify-content: space-between;
  margin-bottom: 6px;
}

.legend {
  justify-content: flex-end;
}

.trend-head-tools {
  display: inline-flex;
  align-items: center;
  justify-content: flex-end;
  gap: 10px;
  flex-wrap: wrap;
  margin-left: auto;
}

.chart-mode-switch {
  display: inline-flex;
  align-items: center;
  gap: 4px;
  padding: 3px;
  border: 1px solid rgba(128, 169, 224, 0.28);
  border-radius: 999px;
  background: linear-gradient(180deg, rgba(8, 16, 30, 0.92), rgba(7, 14, 27, 0.98));
  box-shadow: inset 0 1px 0 rgba(188, 218, 255, 0.08);
}

button.trend-mode-btn {
  width: auto;
  min-width: 72px;
  min-height: 30px;
  padding: 5px 11px;
  border: 1px solid transparent;
  border-radius: 999px;
  background: transparent;
  box-shadow: none;
  color: #9cb7df;
  font-size: 11px;
  font-weight: 700;
  letter-spacing: 0.04em;
  text-shadow: none;
}

button.trend-mode-btn:hover:not(:disabled) {
  filter: none;
  color: #e4f0ff;
}

button.trend-mode-btn.active {
  border-color: rgba(120, 191, 255, 0.56);
  background: linear-gradient(135deg, rgba(98, 197, 255, 0.96), rgba(86, 136, 255, 0.96));
  box-shadow:
    inset 0 1px 0 rgba(242, 249, 255, 0.25),
    0 8px 18px rgba(9, 18, 36, 0.3);
  color: #08111f;
}

button.trend-mode-btn.active:hover:not(:disabled) {
  color: #08111f;
}

.swatch {
  display: inline-block;
  width: 9px;
  height: 9px;
  border-radius: 50%;
  margin-right: 5px;
}

.swatch.x {
  background: var(--x);
}

.swatch.y {
  background: var(--y);
}

.swatch.z {
  background: var(--z);
}

.swatch.t {
  background: var(--t);
}

.fft-grid {
  display: grid;
  grid-template-columns: repeat(3, minmax(0, 1fr));
  gap: 7px;
}

.fft-card {
  padding: 6px;
  border: 1px solid var(--line-soft);
  border-radius: var(--radius-sm);
  background: linear-gradient(180deg, rgba(8, 16, 30, 0.9), rgba(7, 14, 27, 0.9));
  transition:
    transform 150ms ease,
    border-color 150ms ease,
    box-shadow 180ms ease;
}

.fft-peak-readout {
  display: inline-flex;
  align-items: center;
  gap: 7px;
  padding: 5px 11px;
  border: 1px solid rgba(137, 182, 246, 0.28);
  border-radius: 999px;
  background:
    linear-gradient(180deg, rgba(18, 33, 57, 0.95), rgba(10, 20, 37, 0.98));
  box-shadow:
    inset 0 1px 0 rgba(214, 231, 255, 0.08),
    0 8px 18px rgba(4, 10, 21, 0.2);
  color: #a9bddc;
  white-space: nowrap;
}

.fft-peak-readout strong {
  color: #edf4ff;
  font-weight: 700;
  letter-spacing: 0.01em;
}

.fft-peak-readout::before {
  content: "";
  width: 7px;
  height: 7px;
  border-radius: 50%;
  background: linear-gradient(135deg, #8fd4ff, #7d9bff);
  box-shadow: 0 0 12px rgba(125, 155, 255, 0.35);
}

.fft-axis-tag {
  display: inline-flex;
  align-items: center;
  gap: 7px;
  padding: 5px 11px;
  border: 1px solid rgba(122, 171, 233, 0.28);
  border-radius: 999px;
  background: linear-gradient(180deg, rgba(11, 23, 42, 0.98), rgba(8, 17, 31, 0.98));
  box-shadow:
    inset 0 1px 0 rgba(215, 231, 255, 0.08),
    0 10px 22px rgba(3, 8, 18, 0.24);
  color: #edf4ff;
  font-weight: 700;
  letter-spacing: 0.025em;
  white-space: nowrap;
}

.fft-axis-tag::before {
  content: "";
  display: block;
  width: 8px;
  height: 8px;
  border-radius: 50%;
  box-shadow: 0 0 12px currentColor;
}

.fft-axis-tag-x {
  border-color: rgba(88, 209, 255, 0.35);
  color: #8be6ff;
}

.fft-axis-tag-x::before {
  background: linear-gradient(135deg, #9be8ff, #58d1ff);
}

.fft-axis-tag-y {
  border-color: rgba(122, 229, 130, 0.35);
  color: #a2f3aa;
}

.fft-axis-tag-y::before {
  background: linear-gradient(135deg, #b4ffba, #7ae582);
}

.fft-axis-tag-z {
  border-color: rgba(255, 191, 105, 0.35);
  color: #ffd39a;
}

.fft-axis-tag-z::before {
  background: linear-gradient(135deg, #ffdcae, #ffbf69);
}

canvas {
  width: 100%;
  height: auto;
  display: block;
  border-radius: 8px;
  border: 1px solid rgba(140, 169, 212, 0.2);
  background:
    linear-gradient(180deg, rgba(255, 255, 255, 0.012), transparent),
    #050c1a;
  transition: border-color 160ms ease, box-shadow 200ms ease;
}

@media (hover: hover) and (pointer: fine) {
  .panel:hover {
    border-color: var(--line);
    box-shadow: 0 10px 24px rgba(0, 0, 0, 0.22), inset 0 1px 0 rgba(184, 209, 251, 0.05);
  }

  .fact:hover,
  .mini-grid > div:hover,
  .meter-card:hover {
    transform: translateY(-1px);
    border-color: var(--hover-border);
    box-shadow: var(--hover-glow);
  }

  .package-card:hover .example-json {
    color: #dbf1ff;
  }

  .checkbox-grid label:hover {
    transform: translateY(-1px);
    border-color: rgba(146, 192, 252, 0.58);
    box-shadow: 0 8px 18px rgba(3, 9, 20, 0.3);
    background: linear-gradient(180deg, rgba(11, 22, 40, 0.96), rgba(7, 14, 26, 0.96));
  }

  .interval-control:hover {
    border-color: rgba(151, 198, 255, 0.58);
    box-shadow: 0 8px 18px rgba(5, 12, 26, 0.28);
  }

  input:hover {
    border-color: rgba(138, 189, 251, 0.55);
    background: #0c1a33;
  }

  button:hover:not(:disabled) {
    background: linear-gradient(135deg, #7cb8ff, #95cdff);
    color: #ffffff;
    border-color: rgba(166, 209, 255, 0.78);
    transform: translateY(-2px);
    box-shadow: 0 14px 24px rgba(54, 115, 203, 0.35), inset 0 1px 0 rgba(238, 247, 255, 0.2);
  }

  button.ghost:hover:not(:disabled),
  button.modal-close:hover:not(:disabled) {
    border-color: rgba(160, 208, 255, 0.72);
    background: linear-gradient(180deg, rgba(23, 41, 70, 0.96), rgba(13, 25, 46, 0.96));
    color: #ffffff;
    box-shadow: 0 12px 24px rgba(7, 16, 33, 0.42), inset 0 1px 0 rgba(193, 223, 255, 0.18);
  }

  button.data-packages-btn:hover:not(:disabled) {
    background:
      linear-gradient(135deg, rgba(137, 220, 255, 0.96), rgba(117, 243, 216, 0.94)),
      linear-gradient(180deg, rgba(14, 28, 49, 0.96), rgba(10, 20, 37, 0.96));
    border-color: rgba(153, 230, 255, 0.88);
    color: #032330;
    box-shadow:
      0 16px 26px rgba(13, 49, 76, 0.34),
      0 0 0 1px rgba(128, 222, 255, 0.32),
      inset 0 1px 0 rgba(230, 250, 255, 0.6);
  }

  button[type="submit"]:hover:not(:disabled) {
    background: linear-gradient(135deg, #6caeff, #8bc8ff);
    color: #ffffff;
  }

  #calibBtn:hover:not(:disabled) {
    background: linear-gradient(180deg, rgba(32, 52, 86, 0.98), rgba(16, 30, 54, 0.98));
    color: #eef5ff;
  }

  #dataPackagesCancelBtn:hover:not(:disabled) {
    background: linear-gradient(180deg, rgba(34, 44, 70, 0.98), rgba(18, 27, 46, 0.98));
    color: #f5f9ff;
  }

  #dataPackagesCloseBtn:hover:not(:disabled) {
    background: linear-gradient(180deg, rgba(44, 67, 108, 0.96), rgba(21, 37, 66, 0.96));
    color: #ffffff;
  }

  .live-pill:hover {
    border-color: rgba(135, 190, 255, 0.5);
    box-shadow: 0 8px 18px rgba(7, 16, 32, 0.35);
  }

  .modal-card:hover {
    border-color: rgba(149, 198, 255, 0.5);
  }

  .fft-card:hover canvas,
  .panel-temp:hover canvas,
  .panel-wide:hover canvas {
    border-color: rgba(155, 199, 249, 0.44);
    box-shadow: inset 0 0 0 1px rgba(160, 207, 255, 0.08);
  }
}

canvas#tempChart {
  min-height: 150px;
}

@media (max-width: 1200px) {
  .top-grid {
    grid-template-columns: repeat(8, minmax(0, 1fr));
  }

  .ops-panel,
  .panel-system {
    grid-column: span 4;
  }

  .panel-memory {
    grid-column: 1 / -1;
  }

  .panel-temp {
    grid-column: 1 / -1;
  }

  .ops-grid {
    grid-template-columns: repeat(3, minmax(0, 1fr));
  }

  .panel-memory .stack {
    grid-template-columns: repeat(2, minmax(0, 1fr));
    grid-template-rows: 1fr;
  }

}

@media (max-width: 900px) {
  .top-grid {
    grid-template-columns: repeat(6, minmax(0, 1fr));
  }

  .ops-panel {
    grid-column: 1 / -1;
  }

  .panel-system,
  .panel-memory {
    grid-column: span 3;
  }

  .panel-temp {
    grid-column: 1 / -1;
  }

  .panel-memory .stack {
    grid-template-columns: 1fr;
  }
}

@media (max-width: 760px) {
  .shell {
    padding: 8px 6px 10px;
  }

  .topbar {
    align-items: flex-start;
    flex-direction: column;
    gap: 7px;
  }

  .live-pill {
    width: 100%;
    justify-content: center;
  }

  .top-grid {
    grid-template-columns: 1fr;
  }

  .panel-temp,
  .ops-panel,
  .panel-system,
  .panel-memory,
  .ops-grid,
  .config-panels,
  .sta-form-inline,
  .facts,
  .mini-grid,
  .fft-grid {
    grid-column: 1 / -1;
    grid-template-columns: 1fr;
  }

  .panel {
    padding: 8px;
  }

  .panel-head {
    flex-wrap: wrap;
    margin-bottom: 6px;
  }

  .action-row {
    width: 100%;
  }

  .action-row button {
    flex: 1;
    min-width: 0;
  }

  .ota-actions {
    grid-template-columns: 1fr;
  }

  .ota-actions button {
    width: 100%;
    min-width: 0;
  }

  .ota-bytes-inline {
    min-width: 0;
    width: 100%;
  }

  .checkbox-grid {
    grid-template-columns: 1fr;
  }

  .package-card {
    grid-template-columns: 1fr;
  }

  .interval-inline {
    align-items: stretch;
    flex-direction: column;
    gap: 6px;
  }

  .interval-inline label {
    font-size: 11px;
  }

  .interval-control {
    width: 100%;
    justify-content: flex-end;
  }

  .example-json {
    min-height: 130px;
  }

  .modal-actions {
    flex-direction: column-reverse;
  }

  .modal-actions button {
    width: 100%;
  }

  .legend {
    justify-content: flex-start;
  }

  .trend-head-tools {
    width: 100%;
    justify-content: space-between;
  }

  canvas#tempChart {
    min-height: 150px;
  }

  canvas#accelChart {
    min-height: 210px;
  }
}

@media (prefers-reduced-motion: reduce) {
  *,
  *::before,
  *::after {
    animation: none !important;
    transition: none !important;
  }
}
  </style>
  <script>
    (() => {
      const slot = document.getElementById("inlineCssSlot");
      if (!slot || !slot.textContent.includes("__INLINE_CSS__")) {
        return;
      }
      const link = document.createElement("link");
      link.rel = "stylesheet";
      link.href = "./style.css";
      document.head.appendChild(link);
    })();
  </script>
  <script id="inlineVendorJsSlot">
    (()=>{var rt=!1,nt=!1,U=[],it=-1;function qt(e){Cn(e)}function Cn(e){U.includes(e)||U.push(e),Tn()}function Ee(e){let t=U.indexOf(e);t!==-1&&t>it&&U.splice(t,1)}function Tn(){!nt&&!rt&&(rt=!0,queueMicrotask(Rn))}function Rn(){rt=!1,nt=!0;for(let e=0;e<U.length;e++)U[e](),it=e;U.length=0,it=-1,nt=!1}var R,D,L,st,ot=!0;function Ut(e){ot=!1,e(),ot=!0}function Wt(e){R=e.reactive,L=e.release,D=t=>e.effect(t,{scheduler:r=>{ot?qt(r):r()}}),st=e.raw}function at(e){D=e}function Gt(e){let t=()=>{};return[n=>{let i=D(n);return e._x_effects||(e._x_effects=new Set,e._x_runEffects=()=>{e._x_effects.forEach(o=>o())}),e._x_effects.add(i),t=()=>{i!==void 0&&(e._x_effects.delete(i),L(i))},i},()=>{t()}]}function ve(e,t){let r=!0,n,i=D(()=>{let o=e();JSON.stringify(o),r?n=o:queueMicrotask(()=>{t(o,n),n=o}),r=!1});return()=>L(i)}var Jt=[],Yt=[],Xt=[];function Zt(e){Xt.push(e)}function ee(e,t){typeof t=="function"?(e._x_cleanups||(e._x_cleanups=[]),e._x_cleanups.push(t)):(t=e,Yt.push(t))}function Ae(e){Jt.push(e)}function Oe(e,t,r){e._x_attributeCleanups||(e._x_attributeCleanups={}),e._x_attributeCleanups[t]||(e._x_attributeCleanups[t]=[]),e._x_attributeCleanups[t].push(r)}function ct(e,t){e._x_attributeCleanups&&Object.entries(e._x_attributeCleanups).forEach(([r,n])=>{(t===void 0||t.includes(r))&&(n.forEach(i=>i()),delete e._x_attributeCleanups[r])})}function Qt(e){if(e._x_cleanups)for(;e._x_cleanups.length;)e._x_cleanups.pop()()}var lt=new MutationObserver(pt),ut=!1;function le(){lt.observe(document,{subtree:!0,childList:!0,attributes:!0,attributeOldValue:!0}),ut=!0}function ft(){Mn(),lt.disconnect(),ut=!1}var ce=[];function Mn(){let e=lt.takeRecords();ce.push(()=>e.length>0&&pt(e));let t=ce.length;queueMicrotask(()=>{if(ce.length===t)for(;ce.length>0;)ce.shift()()})}function _(e){if(!ut)return e();ft();let t=e();return le(),t}var dt=!1,Se=[];function er(){dt=!0}function tr(){dt=!1,pt(Se),Se=[]}function pt(e){if(dt){Se=Se.concat(e);return}let t=new Set,r=new Set,n=new Map,i=new Map;for(let o=0;o<e.length;o++)if(!e[o].target._x_ignoreMutationObserver&&(e[o].type==="childList"&&(e[o].addedNodes.forEach(s=>s.nodeType===1&&t.add(s)),e[o].removedNodes.forEach(s=>s.nodeType===1&&r.add(s))),e[o].type==="attributes")){let s=e[o].target,a=e[o].attributeName,c=e[o].oldValue,l=()=>{n.has(s)||n.set(s,[]),n.get(s).push({name:a,value:s.getAttribute(a)})},u=()=>{i.has(s)||i.set(s,[]),i.get(s).push(a)};s.hasAttribute(a)&&c===null?l():s.hasAttribute(a)?(u(),l()):u()}i.forEach((o,s)=>{ct(s,o)}),n.forEach((o,s)=>{Jt.forEach(a=>a(s,o))});for(let o of r)t.has(o)||Yt.forEach(s=>s(o));t.forEach(o=>{o._x_ignoreSelf=!0,o._x_ignore=!0});for(let o of t)r.has(o)||o.isConnected&&(delete o._x_ignoreSelf,delete o._x_ignore,Xt.forEach(s=>s(o)),o._x_ignore=!0,o._x_ignoreSelf=!0);t.forEach(o=>{delete o._x_ignoreSelf,delete o._x_ignore}),t=null,r=null,n=null,i=null}function Ce(e){return F(j(e))}function P(e,t,r){return e._x_dataStack=[t,...j(r||e)],()=>{e._x_dataStack=e._x_dataStack.filter(n=>n!==t)}}function j(e){return e._x_dataStack?e._x_dataStack:typeof ShadowRoot=="function"&&e instanceof ShadowRoot?j(e.host):e.parentNode?j(e.parentNode):[]}function F(e){return new Proxy({objects:e},Nn)}var Nn={ownKeys({objects:e}){return Array.from(new Set(e.flatMap(t=>Object.keys(t))))},has({objects:e},t){return t==Symbol.unscopables?!1:e.some(r=>Object.prototype.hasOwnProperty.call(r,t)||Reflect.has(r,t))},get({objects:e},t,r){return t=="toJSON"?Dn:Reflect.get(e.find(n=>Reflect.has(n,t))||{},t,r)},set({objects:e},t,r,n){let i=e.find(s=>Object.prototype.hasOwnProperty.call(s,t))||e[e.length-1],o=Object.getOwnPropertyDescriptor(i,t);return o?.set&&o?.get?o.set.call(n,r)||!0:Reflect.set(i,t,r)}};function Dn(){return Reflect.ownKeys(this).reduce((t,r)=>(t[r]=Reflect.get(this,r),t),{})}function Te(e){let t=n=>typeof n=="object"&&!Array.isArray(n)&&n!==null,r=(n,i="")=>{Object.entries(Object.getOwnPropertyDescriptors(n)).forEach(([o,{value:s,enumerable:a}])=>{if(a===!1||s===void 0||typeof s=="object"&&s!==null&&s.__v_skip)return;let c=i===""?o:`${i}.${o}`;typeof s=="object"&&s!==null&&s._x_interceptor?n[o]=s.initialize(e,c,o):t(s)&&s!==n&&!(s instanceof Element)&&r(s,c)})};return r(e)}function Re(e,t=()=>{}){let r={initialValue:void 0,_x_interceptor:!0,initialize(n,i,o){return e(this.initialValue,()=>Pn(n,i),s=>mt(n,i,s),i,o)}};return t(r),n=>{if(typeof n=="object"&&n!==null&&n._x_interceptor){let i=r.initialize.bind(r);r.initialize=(o,s,a)=>{let c=n.initialize(o,s,a);return r.initialValue=c,i(o,s,a)}}else r.initialValue=n;return r}}function Pn(e,t){return t.split(".").reduce((r,n)=>r[n],e)}function mt(e,t,r){if(typeof t=="string"&&(t=t.split(".")),t.length===1)e[t[0]]=r;else{if(t.length===0)throw error;return e[t[0]]||(e[t[0]]={}),mt(e[t[0]],t.slice(1),r)}}var rr={};function y(e,t){rr[e]=t}function ue(e,t){return Object.entries(rr).forEach(([r,n])=>{let i=null;function o(){if(i)return i;{let[s,a]=_t(t);return i={interceptor:Re,...s},ee(t,a),i}}Object.defineProperty(e,`$${r}`,{get(){return n(t,o())},enumerable:!1})}),e}function nr(e,t,r,...n){try{return r(...n)}catch(i){te(i,e,t)}}function te(e,t,r=void 0){e=Object.assign(e??{message:"No error message given."},{el:t,expression:r}),console.warn(`Alpine Expression Error: ${e.message}

${r?'Expression: "'+r+`"

`:""}`,t),setTimeout(()=>{throw e},0)}var Me=!0;function De(e){let t=Me;Me=!1;let r=e();return Me=t,r}function M(e,t,r={}){let n;return x(e,t)(i=>n=i,r),n}function x(...e){return ir(...e)}var ir=gt;function or(e){ir=e}function gt(e,t){let r={};ue(r,e);let n=[r,...j(e)],i=typeof t=="function"?In(n,t):Ln(n,t,e);return nr.bind(null,e,t,i)}function In(e,t){return(r=()=>{},{scope:n={},params:i=[]}={})=>{let o=t.apply(F([n,...e]),i);Ne(r,o)}}var ht={};function kn(e,t){if(ht[e])return ht[e];let r=Object.getPrototypeOf(async function(){}).constructor,n=/^[\n\s]*if.*\(.*\)/.test(e.trim())||/^(let|const)\s/.test(e.trim())?`(async()=>{ ${e} })()`:e,o=(()=>{try{let s=new r(["__self","scope"],`with (scope) { __self.result = ${n} }; __self.finished = true; return __self.result;`);return Object.defineProperty(s,"name",{value:`[Alpine] ${e}`}),s}catch(s){return te(s,t,e),Promise.resolve()}})();return ht[e]=o,o}function Ln(e,t,r){let n=kn(t,r);return(i=()=>{},{scope:o={},params:s=[]}={})=>{n.result=void 0,n.finished=!1;let a=F([o,...e]);if(typeof n=="function"){let c=n(n,a).catch(l=>te(l,r,t));n.finished?(Ne(i,n.result,a,s,r),n.result=void 0):c.then(l=>{Ne(i,l,a,s,r)}).catch(l=>te(l,r,t)).finally(()=>n.result=void 0)}}}function Ne(e,t,r,n,i){if(Me&&typeof t=="function"){let o=t.apply(r,n);o instanceof Promise?o.then(s=>Ne(e,s,r,n)).catch(s=>te(s,i,t)):e(o)}else typeof t=="object"&&t instanceof Promise?t.then(o=>e(o)):e(t)}var bt="x-";function C(e=""){return bt+e}function sr(e){bt=e}var Pe={};function d(e,t){return Pe[e]=t,{before(r){if(!Pe[r]){console.warn(String.raw`Cannot find directive \`${r}\`. \`${e}\` will use the default order of execution`);return}let n=W.indexOf(r);W.splice(n>=0?n:W.indexOf("DEFAULT"),0,e)}}}function ar(e){return Object.keys(Pe).includes(e)}function de(e,t,r){if(t=Array.from(t),e._x_virtualDirectives){let o=Object.entries(e._x_virtualDirectives).map(([a,c])=>({name:a,value:c})),s=wt(o);o=o.map(a=>s.find(c=>c.name===a.name)?{name:`x-bind:${a.name}`,value:`"${a.value}"`}:a),t=t.concat(o)}let n={};return t.map(ur((o,s)=>n[o]=s)).filter(dr).map(jn(n,r)).sort(Fn).map(o=>$n(e,o))}function wt(e){return Array.from(e).map(ur()).filter(t=>!dr(t))}var xt=!1,fe=new Map,cr=Symbol();function lr(e){xt=!0;let t=Symbol();cr=t,fe.set(t,[]);let r=()=>{for(;fe.get(t).length;)fe.get(t).shift()();fe.delete(t)},n=()=>{xt=!1,r()};e(r),n()}function _t(e){let t=[],r=a=>t.push(a),[n,i]=Gt(e);return t.push(i),[{Alpine:B,effect:n,cleanup:r,evaluateLater:x.bind(x,e),evaluate:M.bind(M,e)},()=>t.forEach(a=>a())]}function $n(e,t){let r=()=>{},n=Pe[t.type]||r,[i,o]=_t(e);Oe(e,t.original,o);let s=()=>{e._x_ignore||e._x_ignoreSelf||(n.inline&&n.inline(e,t,i),n=n.bind(n,e,t,i),xt?fe.get(cr).push(n):n())};return s.runCleanups=o,s}var Ie=(e,t)=>({name:r,value:n})=>(r.startsWith(e)&&(r=r.replace(e,t)),{name:r,value:n}),ke=e=>e;function ur(e=()=>{}){return({name:t,value:r})=>{let{name:n,value:i}=fr.reduce((o,s)=>s(o),{name:t,value:r});return n!==t&&e(n,t),{name:n,value:i}}}var fr=[];function re(e){fr.push(e)}function dr({name:e}){return pr().test(e)}var pr=()=>new RegExp(`^${bt}([^:^.]+)\\b`);function jn(e,t){return({name:r,value:n})=>{let i=r.match(pr()),o=r.match(/:([a-zA-Z0-9\-_:]+)/),s=r.match(/\.[^.\]]+(?=[^\]]*$)/g)||[],a=t||e[r]||r;return{type:i?i[1]:null,value:o?o[1]:null,modifiers:s.map(c=>c.replace(".","")),expression:n,original:a}}}var yt="DEFAULT",W=["ignore","ref","data","id","anchor","bind","init","for","model","modelable","transition","show","if",yt,"teleport"];function Fn(e,t){let r=W.indexOf(e.type)===-1?yt:e.type,n=W.indexOf(t.type)===-1?yt:t.type;return W.indexOf(r)-W.indexOf(n)}function G(e,t,r={}){e.dispatchEvent(new CustomEvent(t,{detail:r,bubbles:!0,composed:!0,cancelable:!0}))}function T(e,t){if(typeof ShadowRoot=="function"&&e instanceof ShadowRoot){Array.from(e.children).forEach(i=>T(i,t));return}let r=!1;if(t(e,()=>r=!0),r)return;let n=e.firstElementChild;for(;n;)T(n,t,!1),n=n.nextElementSibling}function E(e,...t){console.warn(`Alpine Warning: ${e}`,...t)}var mr=!1;function _r(){mr&&E("Alpine has already been initialized on this page. Calling Alpine.start() more than once can cause problems."),mr=!0,document.body||E("Unable to initialize. Trying to load Alpine before `<body>` is available. Did you forget to add `defer` in Alpine's `<script>` tag?"),G(document,"alpine:init"),G(document,"alpine:initializing"),le(),Zt(t=>S(t,T)),ee(t=>vt(t)),Ae((t,r)=>{de(t,r).forEach(n=>n())});let e=t=>!J(t.parentElement,!0);Array.from(document.querySelectorAll(xr().join(","))).filter(e).forEach(t=>{S(t)}),G(document,"alpine:initialized"),setTimeout(()=>{Bn()})}var Et=[],hr=[];function gr(){return Et.map(e=>e())}function xr(){return Et.concat(hr).map(e=>e())}function Le(e){Et.push(e)}function $e(e){hr.push(e)}function J(e,t=!1){return z(e,r=>{if((t?xr():gr()).some(i=>r.matches(i)))return!0})}function z(e,t){if(e){if(t(e))return e;if(e._x_teleportBack&&(e=e._x_teleportBack),!!e.parentElement)return z(e.parentElement,t)}}function yr(e){return gr().some(t=>e.matches(t))}var br=[];function wr(e){br.push(e)}function S(e,t=T,r=()=>{}){lr(()=>{t(e,(n,i)=>{r(n,i),br.forEach(o=>o(n,i)),de(n,n.attributes).forEach(o=>o()),n._x_ignore&&i()})})}function vt(e,t=T){t(e,r=>{ct(r),Qt(r)})}function Bn(){[["ui","dialog",["[x-dialog], [x-popover]"]],["anchor","anchor",["[x-anchor]"]],["sort","sort",["[x-sort]"]]].forEach(([t,r,n])=>{ar(r)||n.some(i=>{if(document.querySelector(i))return E(`found "${i}", but missing ${t} plugin`),!0})})}var St=[],At=!1;function ne(e=()=>{}){return queueMicrotask(()=>{At||setTimeout(()=>{je()})}),new Promise(t=>{St.push(()=>{e(),t()})})}function je(){for(At=!1;St.length;)St.shift()()}function Er(){At=!0}function pe(e,t){return Array.isArray(t)?vr(e,t.join(" ")):typeof t=="object"&&t!==null?zn(e,t):typeof t=="function"?pe(e,t()):vr(e,t)}function vr(e,t){let r=o=>o.split(" ").filter(Boolean),n=o=>o.split(" ").filter(s=>!e.classList.contains(s)).filter(Boolean),i=o=>(e.classList.add(...o),()=>{e.classList.remove(...o)});return t=t===!0?t="":t||"",i(n(t))}function zn(e,t){let r=a=>a.split(" ").filter(Boolean),n=Object.entries(t).flatMap(([a,c])=>c?r(a):!1).filter(Boolean),i=Object.entries(t).flatMap(([a,c])=>c?!1:r(a)).filter(Boolean),o=[],s=[];return i.forEach(a=>{e.classList.contains(a)&&(e.classList.remove(a),s.push(a))}),n.forEach(a=>{e.classList.contains(a)||(e.classList.add(a),o.push(a))}),()=>{s.forEach(a=>e.classList.add(a)),o.forEach(a=>e.classList.remove(a))}}function Y(e,t){return typeof t=="object"&&t!==null?Kn(e,t):Hn(e,t)}function Kn(e,t){let r={};return Object.entries(t).forEach(([n,i])=>{r[n]=e.style[n],n.startsWith("--")||(n=Vn(n)),e.style.setProperty(n,i)}),setTimeout(()=>{e.style.length===0&&e.removeAttribute("style")}),()=>{Y(e,r)}}function Hn(e,t){let r=e.getAttribute("style",t);return e.setAttribute("style",t),()=>{e.setAttribute("style",r||"")}}function Vn(e){return e.replace(/([a-z])([A-Z])/g,"$1-$2").toLowerCase()}function me(e,t=()=>{}){let r=!1;return function(){r?t.apply(this,arguments):(r=!0,e.apply(this,arguments))}}d("transition",(e,{value:t,modifiers:r,expression:n},{evaluate:i})=>{typeof n=="function"&&(n=i(n)),n!==!1&&(!n||typeof n=="boolean"?Un(e,r,t):qn(e,n,t))});function qn(e,t,r){Sr(e,pe,""),{enter:i=>{e._x_transition.enter.during=i},"enter-start":i=>{e._x_transition.enter.start=i},"enter-end":i=>{e._x_transition.enter.end=i},leave:i=>{e._x_transition.leave.during=i},"leave-start":i=>{e._x_transition.leave.start=i},"leave-end":i=>{e._x_transition.leave.end=i}}[r](t)}function Un(e,t,r){Sr(e,Y);let n=!t.includes("in")&&!t.includes("out")&&!r,i=n||t.includes("in")||["enter"].includes(r),o=n||t.includes("out")||["leave"].includes(r);t.includes("in")&&!n&&(t=t.filter((g,b)=>b<t.indexOf("out"))),t.includes("out")&&!n&&(t=t.filter((g,b)=>b>t.indexOf("out")));let s=!t.includes("opacity")&&!t.includes("scale"),a=s||t.includes("opacity"),c=s||t.includes("scale"),l=a?0:1,u=c?_e(t,"scale",95)/100:1,p=_e(t,"delay",0)/1e3,m=_e(t,"origin","center"),w="opacity, transform",$=_e(t,"duration",150)/1e3,we=_e(t,"duration",75)/1e3,f="cubic-bezier(0.4, 0.0, 0.2, 1)";i&&(e._x_transition.enter.during={transformOrigin:m,transitionDelay:`${p}s`,transitionProperty:w,transitionDuration:`${$}s`,transitionTimingFunction:f},e._x_transition.enter.start={opacity:l,transform:`scale(${u})`},e._x_transition.enter.end={opacity:1,transform:"scale(1)"}),o&&(e._x_transition.leave.during={transformOrigin:m,transitionDelay:`${p}s`,transitionProperty:w,transitionDuration:`${we}s`,transitionTimingFunction:f},e._x_transition.leave.start={opacity:1,transform:"scale(1)"},e._x_transition.leave.end={opacity:l,transform:`scale(${u})`})}function Sr(e,t,r={}){e._x_transition||(e._x_transition={enter:{during:r,start:r,end:r},leave:{during:r,start:r,end:r},in(n=()=>{},i=()=>{}){Fe(e,t,{during:this.enter.during,start:this.enter.start,end:this.enter.end},n,i)},out(n=()=>{},i=()=>{}){Fe(e,t,{during:this.leave.during,start:this.leave.start,end:this.leave.end},n,i)}})}window.Element.prototype._x_toggleAndCascadeWithTransitions=function(e,t,r,n){let i=document.visibilityState==="visible"?requestAnimationFrame:setTimeout,o=()=>i(r);if(t){e._x_transition&&(e._x_transition.enter||e._x_transition.leave)?e._x_transition.enter&&(Object.entries(e._x_transition.enter.during).length||Object.entries(e._x_transition.enter.start).length||Object.entries(e._x_transition.enter.end).length)?e._x_transition.in(r):o():e._x_transition?e._x_transition.in(r):o();return}e._x_hidePromise=e._x_transition?new Promise((s,a)=>{e._x_transition.out(()=>{},()=>s(n)),e._x_transitioning&&e._x_transitioning.beforeCancel(()=>a({isFromCancelledTransition:!0}))}):Promise.resolve(n),queueMicrotask(()=>{let s=Ar(e);s?(s._x_hideChildren||(s._x_hideChildren=[]),s._x_hideChildren.push(e)):i(()=>{let a=c=>{let l=Promise.all([c._x_hidePromise,...(c._x_hideChildren||[]).map(a)]).then(([u])=>u?.());return delete c._x_hidePromise,delete c._x_hideChildren,l};a(e).catch(c=>{if(!c.isFromCancelledTransition)throw c})})})};function Ar(e){let t=e.parentNode;if(t)return t._x_hidePromise?t:Ar(t)}function Fe(e,t,{during:r,start:n,end:i}={},o=()=>{},s=()=>{}){if(e._x_transitioning&&e._x_transitioning.cancel(),Object.keys(r).length===0&&Object.keys(n).length===0&&Object.keys(i).length===0){o(),s();return}let a,c,l;Wn(e,{start(){a=t(e,n)},during(){c=t(e,r)},before:o,end(){a(),l=t(e,i)},after:s,cleanup(){c(),l()}})}function Wn(e,t){let r,n,i,o=me(()=>{_(()=>{r=!0,n||t.before(),i||(t.end(),je()),t.after(),e.isConnected&&t.cleanup(),delete e._x_transitioning})});e._x_transitioning={beforeCancels:[],beforeCancel(s){this.beforeCancels.push(s)},cancel:me(function(){for(;this.beforeCancels.length;)this.beforeCancels.shift()();o()}),finish:o},_(()=>{t.start(),t.during()}),Er(),requestAnimationFrame(()=>{if(r)return;let s=Number(getComputedStyle(e).transitionDuration.replace(/,.*/,"").replace("s",""))*1e3,a=Number(getComputedStyle(e).transitionDelay.replace(/,.*/,"").replace("s",""))*1e3;s===0&&(s=Number(getComputedStyle(e).animationDuration.replace("s",""))*1e3),_(()=>{t.before()}),n=!0,requestAnimationFrame(()=>{r||(_(()=>{t.end()}),je(),setTimeout(e._x_transitioning.finish,s+a),i=!0)})})}function _e(e,t,r){if(e.indexOf(t)===-1)return r;let n=e[e.indexOf(t)+1];if(!n||t==="scale"&&isNaN(n))return r;if(t==="duration"||t==="delay"){let i=n.match(/([0-9]+)ms/);if(i)return i[1]}return t==="origin"&&["top","right","left","center","bottom"].includes(e[e.indexOf(t)+2])?[n,e[e.indexOf(t)+2]].join(" "):n}var I=!1;function A(e,t=()=>{}){return(...r)=>I?t(...r):e(...r)}function Or(e){return(...t)=>I&&e(...t)}var Cr=[];function K(e){Cr.push(e)}function Tr(e,t){Cr.forEach(r=>r(e,t)),I=!0,Mr(()=>{S(t,(r,n)=>{n(r,()=>{})})}),I=!1}var Be=!1;function Rr(e,t){t._x_dataStack||(t._x_dataStack=e._x_dataStack),I=!0,Be=!0,Mr(()=>{Gn(t)}),I=!1,Be=!1}function Gn(e){let t=!1;S(e,(n,i)=>{T(n,(o,s)=>{if(t&&yr(o))return s();t=!0,i(o,s)})})}function Mr(e){let t=D;at((r,n)=>{let i=t(r);return L(i),()=>{}}),e(),at(t)}function he(e,t,r,n=[]){switch(e._x_bindings||(e._x_bindings=R({})),e._x_bindings[t]=r,t=n.includes("camel")?ri(t):t,t){case"value":Jn(e,r);break;case"style":Xn(e,r);break;case"class":Yn(e,r);break;case"selected":case"checked":Zn(e,t,r);break;default:Dr(e,t,r);break}}function Jn(e,t){if(e.type==="radio")e.attributes.value===void 0&&(e.value=t),window.fromModel&&(typeof t=="boolean"?e.checked=ge(e.value)===t:e.checked=Nr(e.value,t));else if(e.type==="checkbox")Number.isInteger(t)?e.value=t:!Array.isArray(t)&&typeof t!="boolean"&&![null,void 0].includes(t)?e.value=String(t):Array.isArray(t)?e.checked=t.some(r=>Nr(r,e.value)):e.checked=!!t;else if(e.tagName==="SELECT")ti(e,t);else{if(e.value===t)return;e.value=t===void 0?"":t}}function Yn(e,t){e._x_undoAddedClasses&&e._x_undoAddedClasses(),e._x_undoAddedClasses=pe(e,t)}function Xn(e,t){e._x_undoAddedStyles&&e._x_undoAddedStyles(),e._x_undoAddedStyles=Y(e,t)}function Zn(e,t,r){Dr(e,t,r),ei(e,t,r)}function Dr(e,t,r){[null,void 0,!1].includes(r)&&ni(t)?e.removeAttribute(t):(Pr(t)&&(r=t),Qn(e,t,r))}function Qn(e,t,r){e.getAttribute(t)!=r&&e.setAttribute(t,r)}function ei(e,t,r){e[t]!==r&&(e[t]=r)}function ti(e,t){let r=[].concat(t).map(n=>n+"");Array.from(e.options).forEach(n=>{n.selected=r.includes(n.value)})}function ri(e){return e.toLowerCase().replace(/-(\w)/g,(t,r)=>r.toUpperCase())}function Nr(e,t){return e==t}function ge(e){return[1,"1","true","on","yes",!0].includes(e)?!0:[0,"0","false","off","no",!1].includes(e)?!1:e?Boolean(e):null}function Pr(e){return["disabled","checked","required","readonly","open","selected","autofocus","itemscope","multiple","novalidate","allowfullscreen","allowpaymentrequest","formnovalidate","autoplay","controls","loop","muted","playsinline","default","ismap","reversed","async","defer","nomodule"].includes(e)}function ni(e){return!["aria-pressed","aria-checked","aria-expanded","aria-selected"].includes(e)}function Ir(e,t,r){return e._x_bindings&&e._x_bindings[t]!==void 0?e._x_bindings[t]:Lr(e,t,r)}function kr(e,t,r,n=!0){if(e._x_bindings&&e._x_bindings[t]!==void 0)return e._x_bindings[t];if(e._x_inlineBindings&&e._x_inlineBindings[t]!==void 0){let i=e._x_inlineBindings[t];return i.extract=n,De(()=>M(e,i.expression))}return Lr(e,t,r)}function Lr(e,t,r){let n=e.getAttribute(t);return n===null?typeof r=="function"?r():r:n===""?!0:Pr(t)?!![t,"true"].includes(n):n}function ze(e,t){var r;return function(){var n=this,i=arguments,o=function(){r=null,e.apply(n,i)};clearTimeout(r),r=setTimeout(o,t)}}function Ke(e,t){let r;return function(){let n=this,i=arguments;r||(e.apply(n,i),r=!0,setTimeout(()=>r=!1,t))}}function He({get:e,set:t},{get:r,set:n}){let i=!0,o,s,a=D(()=>{let c=e(),l=r();if(i)n(Ot(c)),i=!1;else{let u=JSON.stringify(c),p=JSON.stringify(l);u!==o?n(Ot(c)):u!==p&&t(Ot(l))}o=JSON.stringify(e()),s=JSON.stringify(r())});return()=>{L(a)}}function Ot(e){return typeof e=="object"?JSON.parse(JSON.stringify(e)):e}function $r(e){(Array.isArray(e)?e:[e]).forEach(r=>r(B))}var X={},jr=!1;function Fr(e,t){if(jr||(X=R(X),jr=!0),t===void 0)return X[e];X[e]=t,typeof t=="object"&&t!==null&&t.hasOwnProperty("init")&&typeof t.init=="function"&&X[e].init(),Te(X[e])}function Br(){return X}var zr={};function Kr(e,t){let r=typeof t!="function"?()=>t:t;return e instanceof Element?Ct(e,r()):(zr[e]=r,()=>{})}function Hr(e){return Object.entries(zr).forEach(([t,r])=>{Object.defineProperty(e,t,{get(){return(...n)=>r(...n)}})}),e}function Ct(e,t,r){let n=[];for(;n.length;)n.pop()();let i=Object.entries(t).map(([s,a])=>({name:s,value:a})),o=wt(i);return i=i.map(s=>o.find(a=>a.name===s.name)?{name:`x-bind:${s.name}`,value:`"${s.value}"`}:s),de(e,i,r).map(s=>{n.push(s.runCleanups),s()}),()=>{for(;n.length;)n.pop()()}}var Vr={};function qr(e,t){Vr[e]=t}function Ur(e,t){return Object.entries(Vr).forEach(([r,n])=>{Object.defineProperty(e,r,{get(){return(...i)=>n.bind(t)(...i)},enumerable:!1})}),e}var ii={get reactive(){return R},get release(){return L},get effect(){return D},get raw(){return st},version:"3.14.1",flushAndStopDeferringMutations:tr,dontAutoEvaluateFunctions:De,disableEffectScheduling:Ut,startObservingMutations:le,stopObservingMutations:ft,setReactivityEngine:Wt,onAttributeRemoved:Oe,onAttributesAdded:Ae,closestDataStack:j,skipDuringClone:A,onlyDuringClone:Or,addRootSelector:Le,addInitSelector:$e,interceptClone:K,addScopeToNode:P,deferMutations:er,mapAttributes:re,evaluateLater:x,interceptInit:wr,setEvaluator:or,mergeProxies:F,extractProp:kr,findClosest:z,onElRemoved:ee,closestRoot:J,destroyTree:vt,interceptor:Re,transition:Fe,setStyles:Y,mutateDom:_,directive:d,entangle:He,throttle:Ke,debounce:ze,evaluate:M,initTree:S,nextTick:ne,prefixed:C,prefix:sr,plugin:$r,magic:y,store:Fr,start:_r,clone:Rr,cloneNode:Tr,bound:Ir,$data:Ce,watch:ve,walk:T,data:qr,bind:Kr},B=ii;function Tt(e,t){let r=Object.create(null),n=e.split(",");for(let i=0;i<n.length;i++)r[n[i]]=!0;return t?i=>!!r[i.toLowerCase()]:i=>!!r[i]}var oi="itemscope,allowfullscreen,formnovalidate,ismap,nomodule,novalidate,readonly";var Ms=Tt(oi+",async,autofocus,autoplay,controls,default,defer,disabled,hidden,loop,open,required,reversed,scoped,seamless,checked,muted,multiple,selected");var Wr=Object.freeze({}),Ns=Object.freeze([]);var si=Object.prototype.hasOwnProperty,xe=(e,t)=>si.call(e,t),H=Array.isArray,ie=e=>Gr(e)==="[object Map]";var ai=e=>typeof e=="string",Ve=e=>typeof e=="symbol",ye=e=>e!==null&&typeof e=="object";var ci=Object.prototype.toString,Gr=e=>ci.call(e),Rt=e=>Gr(e).slice(8,-1);var qe=e=>ai(e)&&e!=="NaN"&&e[0]!=="-"&&""+parseInt(e,10)===e;var Ue=e=>{let t=Object.create(null);return r=>t[r]||(t[r]=e(r))},li=/-(\w)/g,Ds=Ue(e=>e.replace(li,(t,r)=>r?r.toUpperCase():"")),ui=/\B([A-Z])/g,Ps=Ue(e=>e.replace(ui,"-$1").toLowerCase()),Mt=Ue(e=>e.charAt(0).toUpperCase()+e.slice(1)),Is=Ue(e=>e?`on${Mt(e)}`:""),Nt=(e,t)=>e!==t&&(e===e||t===t);var Dt=new WeakMap,be=[],k,Z=Symbol("iterate"),Pt=Symbol("Map key iterate");function fi(e){return e&&e._isEffect===!0}function en(e,t=Wr){fi(e)&&(e=e.raw);let r=pi(e,t);return t.lazy||r(),r}function tn(e){e.active&&(rn(e),e.options.onStop&&e.options.onStop(),e.active=!1)}var di=0;function pi(e,t){let r=function(){if(!r.active)return e();if(!be.includes(r)){rn(r);try{return _i(),be.push(r),k=r,e()}finally{be.pop(),nn(),k=be[be.length-1]}}};return r.id=di++,r.allowRecurse=!!t.allowRecurse,r._isEffect=!0,r.active=!0,r.raw=e,r.deps=[],r.options=t,r}function rn(e){let{deps:t}=e;if(t.length){for(let r=0;r<t.length;r++)t[r].delete(e);t.length=0}}var oe=!0,kt=[];function mi(){kt.push(oe),oe=!1}function _i(){kt.push(oe),oe=!0}function nn(){let e=kt.pop();oe=e===void 0?!0:e}function N(e,t,r){if(!oe||k===void 0)return;let n=Dt.get(e);n||Dt.set(e,n=new Map);let i=n.get(r);i||n.set(r,i=new Set),i.has(k)||(i.add(k),k.deps.push(i),k.options.onTrack&&k.options.onTrack({effect:k,target:e,type:t,key:r}))}function q(e,t,r,n,i,o){let s=Dt.get(e);if(!s)return;let a=new Set,c=u=>{u&&u.forEach(p=>{(p!==k||p.allowRecurse)&&a.add(p)})};if(t==="clear")s.forEach(c);else if(r==="length"&&H(e))s.forEach((u,p)=>{(p==="length"||p>=n)&&c(u)});else switch(r!==void 0&&c(s.get(r)),t){case"add":H(e)?qe(r)&&c(s.get("length")):(c(s.get(Z)),ie(e)&&c(s.get(Pt)));break;case"delete":H(e)||(c(s.get(Z)),ie(e)&&c(s.get(Pt)));break;case"set":ie(e)&&c(s.get(Z));break}let l=u=>{u.options.onTrigger&&u.options.onTrigger({effect:u,target:e,key:r,type:t,newValue:n,oldValue:i,oldTarget:o}),u.options.scheduler?u.options.scheduler(u):u()};a.forEach(l)}var hi=Tt("__proto__,__v_isRef,__isVue"),on=new Set(Object.getOwnPropertyNames(Symbol).map(e=>Symbol[e]).filter(Ve)),gi=sn();var xi=sn(!0);var Jr=yi();function yi(){let e={};return["includes","indexOf","lastIndexOf"].forEach(t=>{e[t]=function(...r){let n=h(this);for(let o=0,s=this.length;o<s;o++)N(n,"get",o+"");let i=n[t](...r);return i===-1||i===!1?n[t](...r.map(h)):i}}),["push","pop","shift","unshift","splice"].forEach(t=>{e[t]=function(...r){mi();let n=h(this)[t].apply(this,r);return nn(),n}}),e}function sn(e=!1,t=!1){return function(n,i,o){if(i==="__v_isReactive")return!e;if(i==="__v_isReadonly")return e;if(i==="__v_raw"&&o===(e?t?ki:un:t?Ii:ln).get(n))return n;let s=H(n);if(!e&&s&&xe(Jr,i))return Reflect.get(Jr,i,o);let a=Reflect.get(n,i,o);return(Ve(i)?on.has(i):hi(i))||(e||N(n,"get",i),t)?a:It(a)?!s||!qe(i)?a.value:a:ye(a)?e?fn(a):Qe(a):a}}var bi=wi();function wi(e=!1){return function(r,n,i,o){let s=r[n];if(!e&&(i=h(i),s=h(s),!H(r)&&It(s)&&!It(i)))return s.value=i,!0;let a=H(r)&&qe(n)?Number(n)<r.length:xe(r,n),c=Reflect.set(r,n,i,o);return r===h(o)&&(a?Nt(i,s)&&q(r,"set",n,i,s):q(r,"add",n,i)),c}}function Ei(e,t){let r=xe(e,t),n=e[t],i=Reflect.deleteProperty(e,t);return i&&r&&q(e,"delete",t,void 0,n),i}function vi(e,t){let r=Reflect.has(e,t);return(!Ve(t)||!on.has(t))&&N(e,"has",t),r}function Si(e){return N(e,"iterate",H(e)?"length":Z),Reflect.ownKeys(e)}var Ai={get:gi,set:bi,deleteProperty:Ei,has:vi,ownKeys:Si},Oi={get:xi,set(e,t){return console.warn(`Set operation on key "${String(t)}" failed: target is readonly.`,e),!0},deleteProperty(e,t){return console.warn(`Delete operation on key "${String(t)}" failed: target is readonly.`,e),!0}};var Lt=e=>ye(e)?Qe(e):e,$t=e=>ye(e)?fn(e):e,jt=e=>e,Ze=e=>Reflect.getPrototypeOf(e);function We(e,t,r=!1,n=!1){e=e.__v_raw;let i=h(e),o=h(t);t!==o&&!r&&N(i,"get",t),!r&&N(i,"get",o);let{has:s}=Ze(i),a=n?jt:r?$t:Lt;if(s.call(i,t))return a(e.get(t));if(s.call(i,o))return a(e.get(o));e!==i&&e.get(t)}function Ge(e,t=!1){let r=this.__v_raw,n=h(r),i=h(e);return e!==i&&!t&&N(n,"has",e),!t&&N(n,"has",i),e===i?r.has(e):r.has(e)||r.has(i)}function Je(e,t=!1){return e=e.__v_raw,!t&&N(h(e),"iterate",Z),Reflect.get(e,"size",e)}function Yr(e){e=h(e);let t=h(this);return Ze(t).has.call(t,e)||(t.add(e),q(t,"add",e,e)),this}function Xr(e,t){t=h(t);let r=h(this),{has:n,get:i}=Ze(r),o=n.call(r,e);o?cn(r,n,e):(e=h(e),o=n.call(r,e));let s=i.call(r,e);return r.set(e,t),o?Nt(t,s)&&q(r,"set",e,t,s):q(r,"add",e,t),this}function Zr(e){let t=h(this),{has:r,get:n}=Ze(t),i=r.call(t,e);i?cn(t,r,e):(e=h(e),i=r.call(t,e));let o=n?n.call(t,e):void 0,s=t.delete(e);return i&&q(t,"delete",e,void 0,o),s}function Qr(){let e=h(this),t=e.size!==0,r=ie(e)?new Map(e):new Set(e),n=e.clear();return t&&q(e,"clear",void 0,void 0,r),n}function Ye(e,t){return function(n,i){let o=this,s=o.__v_raw,a=h(s),c=t?jt:e?$t:Lt;return!e&&N(a,"iterate",Z),s.forEach((l,u)=>n.call(i,c(l),c(u),o))}}function Xe(e,t,r){return function(...n){let i=this.__v_raw,o=h(i),s=ie(o),a=e==="entries"||e===Symbol.iterator&&s,c=e==="keys"&&s,l=i[e](...n),u=r?jt:t?$t:Lt;return!t&&N(o,"iterate",c?Pt:Z),{next(){let{value:p,done:m}=l.next();return m?{value:p,done:m}:{value:a?[u(p[0]),u(p[1])]:u(p),done:m}},[Symbol.iterator](){return this}}}}function V(e){return function(...t){{let r=t[0]?`on key "${t[0]}" `:"";console.warn(`${Mt(e)} operation ${r}failed: target is readonly.`,h(this))}return e==="delete"?!1:this}}function Ci(){let e={get(o){return We(this,o)},get size(){return Je(this)},has:Ge,add:Yr,set:Xr,delete:Zr,clear:Qr,forEach:Ye(!1,!1)},t={get(o){return We(this,o,!1,!0)},get size(){return Je(this)},has:Ge,add:Yr,set:Xr,delete:Zr,clear:Qr,forEach:Ye(!1,!0)},r={get(o){return We(this,o,!0)},get size(){return Je(this,!0)},has(o){return Ge.call(this,o,!0)},add:V("add"),set:V("set"),delete:V("delete"),clear:V("clear"),forEach:Ye(!0,!1)},n={get(o){return We(this,o,!0,!0)},get size(){return Je(this,!0)},has(o){return Ge.call(this,o,!0)},add:V("add"),set:V("set"),delete:V("delete"),clear:V("clear"),forEach:Ye(!0,!0)};return["keys","values","entries",Symbol.iterator].forEach(o=>{e[o]=Xe(o,!1,!1),r[o]=Xe(o,!0,!1),t[o]=Xe(o,!1,!0),n[o]=Xe(o,!0,!0)}),[e,r,t,n]}var[Ti,Ri,Mi,Ni]=Ci();function an(e,t){let r=t?e?Ni:Mi:e?Ri:Ti;return(n,i,o)=>i==="__v_isReactive"?!e:i==="__v_isReadonly"?e:i==="__v_raw"?n:Reflect.get(xe(r,i)&&i in n?r:n,i,o)}var Di={get:an(!1,!1)};var Pi={get:an(!0,!1)};function cn(e,t,r){let n=h(r);if(n!==r&&t.call(e,n)){let i=Rt(e);console.warn(`Reactive ${i} contains both the raw and reactive versions of the same object${i==="Map"?" as keys":""}, which can lead to inconsistencies. Avoid differentiating between the raw and reactive versions of an object and only use the reactive version if possible.`)}}var ln=new WeakMap,Ii=new WeakMap,un=new WeakMap,ki=new WeakMap;function Li(e){switch(e){case"Object":case"Array":return 1;case"Map":case"Set":case"WeakMap":case"WeakSet":return 2;default:return 0}}function $i(e){return e.__v_skip||!Object.isExtensible(e)?0:Li(Rt(e))}function Qe(e){return e&&e.__v_isReadonly?e:dn(e,!1,Ai,Di,ln)}function fn(e){return dn(e,!0,Oi,Pi,un)}function dn(e,t,r,n,i){if(!ye(e))return console.warn(`value cannot be made reactive: ${String(e)}`),e;if(e.__v_raw&&!(t&&e.__v_isReactive))return e;let o=i.get(e);if(o)return o;let s=$i(e);if(s===0)return e;let a=new Proxy(e,s===2?n:r);return i.set(e,a),a}function h(e){return e&&h(e.__v_raw)||e}function It(e){return Boolean(e&&e.__v_isRef===!0)}y("nextTick",()=>ne);y("dispatch",e=>G.bind(G,e));y("watch",(e,{evaluateLater:t,cleanup:r})=>(n,i)=>{let o=t(n),a=ve(()=>{let c;return o(l=>c=l),c},i);r(a)});y("store",Br);y("data",e=>Ce(e));y("root",e=>J(e));y("refs",e=>(e._x_refs_proxy||(e._x_refs_proxy=F(ji(e))),e._x_refs_proxy));function ji(e){let t=[];return z(e,r=>{r._x_refs&&t.push(r._x_refs)}),t}var Ft={};function Bt(e){return Ft[e]||(Ft[e]=0),++Ft[e]}function pn(e,t){return z(e,r=>{if(r._x_ids&&r._x_ids[t])return!0})}function mn(e,t){e._x_ids||(e._x_ids={}),e._x_ids[t]||(e._x_ids[t]=Bt(t))}y("id",(e,{cleanup:t})=>(r,n=null)=>{let i=`${r}${n?`-${n}`:""}`;return Fi(e,i,t,()=>{let o=pn(e,r),s=o?o._x_ids[r]:Bt(r);return n?`${r}-${s}-${n}`:`${r}-${s}`})});K((e,t)=>{e._x_id&&(t._x_id=e._x_id)});function Fi(e,t,r,n){if(e._x_id||(e._x_id={}),e._x_id[t])return e._x_id[t];let i=n();return e._x_id[t]=i,r(()=>{delete e._x_id[t]}),i}y("el",e=>e);_n("Focus","focus","focus");_n("Persist","persist","persist");function _n(e,t,r){y(t,n=>E(`You can't use [$${t}] without first installing the "${e}" plugin here: https://alpinejs.dev/plugins/${r}`,n))}d("modelable",(e,{expression:t},{effect:r,evaluateLater:n,cleanup:i})=>{let o=n(t),s=()=>{let u;return o(p=>u=p),u},a=n(`${t} = __placeholder`),c=u=>a(()=>{},{scope:{__placeholder:u}}),l=s();c(l),queueMicrotask(()=>{if(!e._x_model)return;e._x_removeModelListeners.default();let u=e._x_model.get,p=e._x_model.set,m=He({get(){return u()},set(w){p(w)}},{get(){return s()},set(w){c(w)}});i(m)})});d("teleport",(e,{modifiers:t,expression:r},{cleanup:n})=>{e.tagName.toLowerCase()!=="template"&&E("x-teleport can only be used on a <template> tag",e);let i=hn(r),o=e.content.cloneNode(!0).firstElementChild;e._x_teleport=o,o._x_teleportBack=e,e.setAttribute("data-teleport-template",!0),o.setAttribute("data-teleport-target",!0),e._x_forwardEvents&&e._x_forwardEvents.forEach(a=>{o.addEventListener(a,c=>{c.stopPropagation(),e.dispatchEvent(new c.constructor(c.type,c))})}),P(o,{},e);let s=(a,c,l)=>{l.includes("prepend")?c.parentNode.insertBefore(a,c):l.includes("append")?c.parentNode.insertBefore(a,c.nextSibling):c.appendChild(a)};_(()=>{s(o,i,t),A(()=>{S(o),o._x_ignore=!0})()}),e._x_teleportPutBack=()=>{let a=hn(r);_(()=>{s(e._x_teleport,a,t)})},n(()=>o.remove())});var Bi=document.createElement("div");function hn(e){let t=A(()=>document.querySelector(e),()=>Bi)();return t||E(`Cannot find x-teleport element for selector: "${e}"`),t}var gn=()=>{};gn.inline=(e,{modifiers:t},{cleanup:r})=>{t.includes("self")?e._x_ignoreSelf=!0:e._x_ignore=!0,r(()=>{t.includes("self")?delete e._x_ignoreSelf:delete e._x_ignore})};d("ignore",gn);d("effect",A((e,{expression:t},{effect:r})=>{r(x(e,t))}));function se(e,t,r,n){let i=e,o=c=>n(c),s={},a=(c,l)=>u=>l(c,u);if(r.includes("dot")&&(t=zi(t)),r.includes("camel")&&(t=Ki(t)),r.includes("passive")&&(s.passive=!0),r.includes("capture")&&(s.capture=!0),r.includes("window")&&(i=window),r.includes("document")&&(i=document),r.includes("debounce")){let c=r[r.indexOf("debounce")+1]||"invalid-wait",l=et(c.split("ms")[0])?Number(c.split("ms")[0]):250;o=ze(o,l)}if(r.includes("throttle")){let c=r[r.indexOf("throttle")+1]||"invalid-wait",l=et(c.split("ms")[0])?Number(c.split("ms")[0]):250;o=Ke(o,l)}return r.includes("prevent")&&(o=a(o,(c,l)=>{l.preventDefault(),c(l)})),r.includes("stop")&&(o=a(o,(c,l)=>{l.stopPropagation(),c(l)})),r.includes("once")&&(o=a(o,(c,l)=>{c(l),i.removeEventListener(t,o,s)})),(r.includes("away")||r.includes("outside"))&&(i=document,o=a(o,(c,l)=>{e.contains(l.target)||l.target.isConnected!==!1&&(e.offsetWidth<1&&e.offsetHeight<1||e._x_isShown!==!1&&c(l))})),r.includes("self")&&(o=a(o,(c,l)=>{l.target===e&&c(l)})),(Vi(t)||yn(t))&&(o=a(o,(c,l)=>{qi(l,r)||c(l)})),i.addEventListener(t,o,s),()=>{i.removeEventListener(t,o,s)}}function zi(e){return e.replace(/-/g,".")}function Ki(e){return e.toLowerCase().replace(/-(\w)/g,(t,r)=>r.toUpperCase())}function et(e){return!Array.isArray(e)&&!isNaN(e)}function Hi(e){return[" ","_"].includes(e)?e:e.replace(/([a-z])([A-Z])/g,"$1-$2").replace(/[_\s]/,"-").toLowerCase()}function Vi(e){return["keydown","keyup"].includes(e)}function yn(e){return["contextmenu","click","mouse"].some(t=>e.includes(t))}function qi(e,t){let r=t.filter(o=>!["window","document","prevent","stop","once","capture","self","away","outside","passive"].includes(o));if(r.includes("debounce")){let o=r.indexOf("debounce");r.splice(o,et((r[o+1]||"invalid-wait").split("ms")[0])?2:1)}if(r.includes("throttle")){let o=r.indexOf("throttle");r.splice(o,et((r[o+1]||"invalid-wait").split("ms")[0])?2:1)}if(r.length===0||r.length===1&&xn(e.key).includes(r[0]))return!1;let i=["ctrl","shift","alt","meta","cmd","super"].filter(o=>r.includes(o));return r=r.filter(o=>!i.includes(o)),!(i.length>0&&i.filter(s=>((s==="cmd"||s==="super")&&(s="meta"),e[`${s}Key`])).length===i.length&&(yn(e.type)||xn(e.key).includes(r[0])))}function xn(e){if(!e)return[];e=Hi(e);let t={ctrl:"control",slash:"/",space:" ",spacebar:" ",cmd:"meta",esc:"escape",up:"arrow-up",down:"arrow-down",left:"arrow-left",right:"arrow-right",period:".",comma:",",equal:"=",minus:"-",underscore:"_"};return t[e]=e,Object.keys(t).map(r=>{if(t[r]===e)return r}).filter(r=>r)}d("model",(e,{modifiers:t,expression:r},{effect:n,cleanup:i})=>{let o=e;t.includes("parent")&&(o=e.parentNode);let s=x(o,r),a;typeof r=="string"?a=x(o,`${r} = __placeholder`):typeof r=="function"&&typeof r()=="string"?a=x(o,`${r()} = __placeholder`):a=()=>{};let c=()=>{let m;return s(w=>m=w),bn(m)?m.get():m},l=m=>{let w;s($=>w=$),bn(w)?w.set(m):a(()=>{},{scope:{__placeholder:m}})};typeof r=="string"&&e.type==="radio"&&_(()=>{e.hasAttribute("name")||e.setAttribute("name",r)});var u=e.tagName.toLowerCase()==="select"||["checkbox","radio"].includes(e.type)||t.includes("lazy")?"change":"input";let p=I?()=>{}:se(e,u,t,m=>{l(zt(e,t,m,c()))});if(t.includes("fill")&&([void 0,null,""].includes(c())||e.type==="checkbox"&&Array.isArray(c())||e.tagName.toLowerCase()==="select"&&e.multiple)&&l(zt(e,t,{target:e},c())),e._x_removeModelListeners||(e._x_removeModelListeners={}),e._x_removeModelListeners.default=p,i(()=>e._x_removeModelListeners.default()),e.form){let m=se(e.form,"reset",[],w=>{ne(()=>e._x_model&&e._x_model.set(zt(e,t,{target:e},c())))});i(()=>m())}e._x_model={get(){return c()},set(m){l(m)}},e._x_forceModelUpdate=m=>{m===void 0&&typeof r=="string"&&r.match(/\./)&&(m=""),window.fromModel=!0,_(()=>he(e,"value",m)),delete window.fromModel},n(()=>{let m=c();t.includes("unintrusive")&&document.activeElement.isSameNode(e)||e._x_forceModelUpdate(m)})});function zt(e,t,r,n){return _(()=>{if(r instanceof CustomEvent&&r.detail!==void 0)return r.detail!==null&&r.detail!==void 0?r.detail:r.target.value;if(e.type==="checkbox")if(Array.isArray(n)){let i=null;return t.includes("number")?i=Kt(r.target.value):t.includes("boolean")?i=ge(r.target.value):i=r.target.value,r.target.checked?n.includes(i)?n:n.concat([i]):n.filter(o=>!Ui(o,i))}else return r.target.checked;else{if(e.tagName.toLowerCase()==="select"&&e.multiple)return t.includes("number")?Array.from(r.target.selectedOptions).map(i=>{let o=i.value||i.text;return Kt(o)}):t.includes("boolean")?Array.from(r.target.selectedOptions).map(i=>{let o=i.value||i.text;return ge(o)}):Array.from(r.target.selectedOptions).map(i=>i.value||i.text);{let i;return e.type==="radio"?r.target.checked?i=r.target.value:i=n:i=r.target.value,t.includes("number")?Kt(i):t.includes("boolean")?ge(i):t.includes("trim")?i.trim():i}}})}function Kt(e){let t=e?parseFloat(e):null;return Wi(t)?t:e}function Ui(e,t){return e==t}function Wi(e){return!Array.isArray(e)&&!isNaN(e)}function bn(e){return e!==null&&typeof e=="object"&&typeof e.get=="function"&&typeof e.set=="function"}d("cloak",e=>queueMicrotask(()=>_(()=>e.removeAttribute(C("cloak")))));$e(()=>`[${C("init")}]`);d("init",A((e,{expression:t},{evaluate:r})=>typeof t=="string"?!!t.trim()&&r(t,{},!1):r(t,{},!1)));d("text",(e,{expression:t},{effect:r,evaluateLater:n})=>{let i=n(t);r(()=>{i(o=>{_(()=>{e.textContent=o})})})});d("html",(e,{expression:t},{effect:r,evaluateLater:n})=>{let i=n(t);r(()=>{i(o=>{_(()=>{e.innerHTML=o,e._x_ignoreSelf=!0,S(e),delete e._x_ignoreSelf})})})});re(Ie(":",ke(C("bind:"))));var wn=(e,{value:t,modifiers:r,expression:n,original:i},{effect:o,cleanup:s})=>{if(!t){let c={};Hr(c),x(e,n)(u=>{Ct(e,u,i)},{scope:c});return}if(t==="key")return Gi(e,n);if(e._x_inlineBindings&&e._x_inlineBindings[t]&&e._x_inlineBindings[t].extract)return;let a=x(e,n);o(()=>a(c=>{c===void 0&&typeof n=="string"&&n.match(/\./)&&(c=""),_(()=>he(e,t,c,r))})),s(()=>{e._x_undoAddedClasses&&e._x_undoAddedClasses(),e._x_undoAddedStyles&&e._x_undoAddedStyles()})};wn.inline=(e,{value:t,modifiers:r,expression:n})=>{t&&(e._x_inlineBindings||(e._x_inlineBindings={}),e._x_inlineBindings[t]={expression:n,extract:!1})};d("bind",wn);function Gi(e,t){e._x_keyExpression=t}Le(()=>`[${C("data")}]`);d("data",(e,{expression:t},{cleanup:r})=>{if(Ji(e))return;t=t===""?"{}":t;let n={};ue(n,e);let i={};Ur(i,n);let o=M(e,t,{scope:i});(o===void 0||o===!0)&&(o={}),ue(o,e);let s=R(o);Te(s);let a=P(e,s);s.init&&M(e,s.init),r(()=>{s.destroy&&M(e,s.destroy),a()})});K((e,t)=>{e._x_dataStack&&(t._x_dataStack=e._x_dataStack,t.setAttribute("data-has-alpine-state",!0))});function Ji(e){return I?Be?!0:e.hasAttribute("data-has-alpine-state"):!1}d("show",(e,{modifiers:t,expression:r},{effect:n})=>{let i=x(e,r);e._x_doHide||(e._x_doHide=()=>{_(()=>{e.style.setProperty("display","none",t.includes("important")?"important":void 0)})}),e._x_doShow||(e._x_doShow=()=>{_(()=>{e.style.length===1&&e.style.display==="none"?e.removeAttribute("style"):e.style.removeProperty("display")})});let o=()=>{e._x_doHide(),e._x_isShown=!1},s=()=>{e._x_doShow(),e._x_isShown=!0},a=()=>setTimeout(s),c=me(p=>p?s():o(),p=>{typeof e._x_toggleAndCascadeWithTransitions=="function"?e._x_toggleAndCascadeWithTransitions(e,p,s,o):p?a():o()}),l,u=!0;n(()=>i(p=>{!u&&p===l||(t.includes("immediate")&&(p?a():o()),c(p),l=p,u=!1)}))});d("for",(e,{expression:t},{effect:r,cleanup:n})=>{let i=Xi(t),o=x(e,i.items),s=x(e,e._x_keyExpression||"index");e._x_prevKeys=[],e._x_lookup={},r(()=>Yi(e,i,o,s)),n(()=>{Object.values(e._x_lookup).forEach(a=>a.remove()),delete e._x_prevKeys,delete e._x_lookup})});function Yi(e,t,r,n){let i=s=>typeof s=="object"&&!Array.isArray(s),o=e;r(s=>{Zi(s)&&s>=0&&(s=Array.from(Array(s).keys(),f=>f+1)),s===void 0&&(s=[]);let a=e._x_lookup,c=e._x_prevKeys,l=[],u=[];if(i(s))s=Object.entries(s).map(([f,g])=>{let b=En(t,g,f,s);n(v=>{u.includes(v)&&E("Duplicate key on x-for",e),u.push(v)},{scope:{index:f,...b}}),l.push(b)});else for(let f=0;f<s.length;f++){let g=En(t,s[f],f,s);n(b=>{u.includes(b)&&E("Duplicate key on x-for",e),u.push(b)},{scope:{index:f,...g}}),l.push(g)}let p=[],m=[],w=[],$=[];for(let f=0;f<c.length;f++){let g=c[f];u.indexOf(g)===-1&&w.push(g)}c=c.filter(f=>!w.includes(f));let we="template";for(let f=0;f<u.length;f++){let g=u[f],b=c.indexOf(g);if(b===-1)c.splice(f,0,g),p.push([we,f]);else if(b!==f){let v=c.splice(f,1)[0],O=c.splice(b-1,1)[0];c.splice(f,0,O),c.splice(b,0,v),m.push([v,O])}else $.push(g);we=g}for(let f=0;f<w.length;f++){let g=w[f];a[g]._x_effects&&a[g]._x_effects.forEach(Ee),a[g].remove(),a[g]=null,delete a[g]}for(let f=0;f<m.length;f++){let[g,b]=m[f],v=a[g],O=a[b],Q=document.createElement("div");_(()=>{O||E('x-for ":key" is undefined or invalid',o,b,a),O.after(Q),v.after(O),O._x_currentIfEl&&O.after(O._x_currentIfEl),Q.before(v),v._x_currentIfEl&&v.after(v._x_currentIfEl),Q.remove()}),O._x_refreshXForScope(l[u.indexOf(b)])}for(let f=0;f<p.length;f++){let[g,b]=p[f],v=g==="template"?o:a[g];v._x_currentIfEl&&(v=v._x_currentIfEl);let O=l[b],Q=u[b],ae=document.importNode(o.content,!0).firstElementChild,Vt=R(O);P(ae,Vt,o),ae._x_refreshXForScope=Sn=>{Object.entries(Sn).forEach(([An,On])=>{Vt[An]=On})},_(()=>{v.after(ae),A(()=>S(ae))()}),typeof Q=="object"&&E("x-for key cannot be an object, it must be a string or an integer",o),a[Q]=ae}for(let f=0;f<$.length;f++)a[$[f]]._x_refreshXForScope(l[u.indexOf($[f])]);o._x_prevKeys=u})}function Xi(e){let t=/,([^,\}\]]*)(?:,([^,\}\]]*))?$/,r=/^\s*\(|\)\s*$/g,n=/([\s\S]*?)\s+(?:in|of)\s+([\s\S]*)/,i=e.match(n);if(!i)return;let o={};o.items=i[2].trim();let s=i[1].replace(r,"").trim(),a=s.match(t);return a?(o.item=s.replace(t,"").trim(),o.index=a[1].trim(),a[2]&&(o.collection=a[2].trim())):o.item=s,o}function En(e,t,r,n){let i={};return/^\[.*\]$/.test(e.item)&&Array.isArray(t)?e.item.replace("[","").replace("]","").split(",").map(s=>s.trim()).forEach((s,a)=>{i[s]=t[a]}):/^\{.*\}$/.test(e.item)&&!Array.isArray(t)&&typeof t=="object"?e.item.replace("{","").replace("}","").split(",").map(s=>s.trim()).forEach(s=>{i[s]=t[s]}):i[e.item]=t,e.index&&(i[e.index]=r),e.collection&&(i[e.collection]=n),i}function Zi(e){return!Array.isArray(e)&&!isNaN(e)}function vn(){}vn.inline=(e,{expression:t},{cleanup:r})=>{let n=J(e);n._x_refs||(n._x_refs={}),n._x_refs[t]=e,r(()=>delete n._x_refs[t])};d("ref",vn);d("if",(e,{expression:t},{effect:r,cleanup:n})=>{e.tagName.toLowerCase()!=="template"&&E("x-if can only be used on a <template> tag",e);let i=x(e,t),o=()=>{if(e._x_currentIfEl)return e._x_currentIfEl;let a=e.content.cloneNode(!0).firstElementChild;return P(a,{},e),_(()=>{e.after(a),A(()=>S(a))()}),e._x_currentIfEl=a,e._x_undoIf=()=>{T(a,c=>{c._x_effects&&c._x_effects.forEach(Ee)}),a.remove(),delete e._x_currentIfEl},a},s=()=>{e._x_undoIf&&(e._x_undoIf(),delete e._x_undoIf)};r(()=>i(a=>{a?o():s()})),n(()=>e._x_undoIf&&e._x_undoIf())});d("id",(e,{expression:t},{evaluate:r})=>{r(t).forEach(i=>mn(e,i))});K((e,t)=>{e._x_ids&&(t._x_ids=e._x_ids)});re(Ie("@",ke(C("on:"))));d("on",A((e,{value:t,modifiers:r,expression:n},{cleanup:i})=>{let o=n?x(e,n):()=>{};e.tagName.toLowerCase()==="template"&&(e._x_forwardEvents||(e._x_forwardEvents=[]),e._x_forwardEvents.includes(t)||e._x_forwardEvents.push(t));let s=se(e,t,r,a=>{o(()=>{},{scope:{$event:a},params:[a]})});i(()=>s())}));tt("Collapse","collapse","collapse");tt("Intersect","intersect","intersect");tt("Focus","trap","focus");tt("Mask","mask","mask");function tt(e,t,r){d(t,n=>E(`You can't use [x-${t}] without first installing the "${e}" plugin here: https://alpinejs.dev/plugins/${r}`,n))}B.setEvaluator(gt);B.setReactivityEngine({reactive:Qe,effect:en,release:tn,raw:h});var Ht=B;window.Alpine=Ht;queueMicrotask(()=>{Ht.start()});})();
  </script>
  <script>
    (() => {
      const slot = document.getElementById("inlineVendorJsSlot");
      if (!slot || !slot.textContent.includes("__INLINE_VENDOR_JS__")) {
        return;
      }
      const libs = ["./vendor/alpinejs.min.js"];
      libs.forEach((src) => {
        const vendor = document.createElement("script");
        vendor.src = src;
        document.head.appendChild(vendor);
      });
    })();
  </script>
</head>

<body>
  <div class="shell">
    <header class="hero topbar">
      <div>
        <p class="eyebrow" id="deviceEyebrow">ESP8266 / ADXL345</p>
        <h1>Vibration Monitor</h1>
      </div>
      <div class="live-pill" aria-live="polite">
        <span class="live-dot" id="liveDot"></span>
        <span id="liveText" x-text="$store.dashboard ? $store.dashboard.liveText : 'Đang đồng bộ'">Đang đồng bộ</span>
      </div>
    </header>

    <main class="layout">
      <div class="top-grid">
        <section class="panel ops-panel">
          <div class="panel-head">
            <h2>Operations</h2>
            <div class="action-row">
              <strong id="sensorBadge" class="badge bad">Offline</strong>
              <button class="ghost" id="calibBtn" type="button">Offset</button>
              <button class="ghost data-packages-btn" id="dataPackagesBtn" type="button" aria-haspopup="dialog" aria-controls="dataPackagesModal">
                <svg viewBox="0 0 24 24" aria-hidden="true" focusable="false">
                  <path d="M4 7.5 12 3l8 4.5v9L12 21l-8-4.5z" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"/>
                  <path d="M4 7.5 12 12l8-4.5M12 12v9" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"/>
                </svg>
                <span>Data packages</span>
              </button>
            </div>
          </div>
          <div class="mini-grid ops-grid compact-values">
            <div><span>Temperature</span><strong id="tempState">No data</strong></div>
            <div><span>Sample rate</span><strong id="sampleRate">-</strong></div>
            <div><span>Samples</span><strong id="sampleCount">-</strong></div>
            <div><span>RMS X</span><strong id="accelXNow">-</strong></div>
            <div><span>RMS Y</span><strong id="accelYNow">-</strong></div>
            <div><span>RMS Z</span><strong id="accelZNow">-</strong></div>
          </div>
          <div class="status-line" id="captureStatus" aria-live="polite">Thiết bị sẽ tự offset khi khởi động.</div>
          <section class="config-block config-block-ota ops-ota-block">
            <div class="panel-head">
              <h2>Firmware OTA</h2>
            </div>
            <form id="otaForm" class="ota-form">
              <input id="otaFirmwareFile" name="firmware" type="file" accept=".bin,application/octet-stream" required />
              <div class="ota-actions">
                <button id="otaUploadBtn" type="submit">Upload firmware</button>
                <div class="ota-bytes-inline compact-values">
                  <span>Bytes</span><strong id="otaBytesText">0 B / -</strong>
                </div>
              </div>
            </form>
            <div class="meter ota-progress" role="progressbar" aria-valuemin="0" aria-valuemax="100" aria-valuenow="0" aria-label="OTA upload progress">
              <div class="meter-fill ota-progress-fill" id="otaProgressFill"></div>
            </div>
            <div class="status-line" id="otaStatus" aria-live="polite">Chọn file firmware `.bin`, sau đó upload OTA.</div>
          </section>
        </section>

        <section class="panel panel-system">
          <div class="panel-head">
            <h2>System</h2>
          </div>
          <div class="facts">
            <div class="fact"><span>Uptime</span><strong id="uptime">-</strong></div>
            <div class="fact"><span>Mode</span><strong id="mode">-</strong></div>
            <div class="fact"><span>STA</span><strong id="staBadge" class="badge bad">Disconnected</strong></div>
            <div class="fact"><span>STA IP</span><strong class="mono" id="staip">-</strong></div>
            <div class="fact">
              <span>STA RSSI</span>
              <strong class="rssi-value">
                <span id="wifiSignalBars" class="wifi-icon" aria-hidden="true">
                  <svg viewBox="0 0 24 24" focusable="false">
                    <path class="wifi-part" data-level="4" d="M2.4 8.6a14.5 14.5 0 0 1 19.2 0" />
                    <path class="wifi-part" data-level="3" d="M5.7 11.8a9.7 9.7 0 0 1 12.6 0" />
                    <path class="wifi-part" data-level="2" d="M9 15a4.8 4.8 0 0 1 6 0" />
                    <circle class="wifi-part" data-level="1" cx="12" cy="18.2" r="1.6" />
                  </svg>
                </span>
                <span id="staRssi">-</span>
              </strong>
            </div>
            <div class="fact"><span>Signal quality</span><strong id="staSignalQuality">-</strong></div>
            <div class="fact"><span>Target SSID</span><strong id="targetSsid">-</strong></div>
            <div class="fact"><span>AP IP</span><strong class="mono" id="apip">-</strong></div>
            <div class="fact"><span>Version</span><strong id="versionSystem">-</strong></div>
            <div class="fact"><span>UUID</span><strong class="mono truncate" id="uuid">-</strong></div>
          </div>
          <div class="system-config">
            <div class="config-panels">
              <section class="config-block config-block-sta">
                <div class="panel-head">
                  <h2>STA Wi-Fi Config</h2>
                </div>
                <form id="staForm" class="sta-form sta-form-inline">
                  <input id="ssid" name="ssid" type="text" placeholder="STA SSID" required />
                  <input id="password" name="password" type="password" placeholder="STA Password" />
                  <button type="submit">Lưu STA và reconnect</button>
                </form>
                <div class="status-line" id="saveStatus" aria-live="polite"></div>
              </section>
              <section class="config-block config-block-socket">
                <div class="panel-head">
                  <h2>Socket.IO Config</h2>
                </div>
                <form id="socketForm" class="sta-form socket-form-inline">
                  <input id="socketServerIp" name="serverIp" type="text" value="192.168.225.47" placeholder="Socket IP (vd: 192.168.225.27)" />
                  <input id="socketServerPort" name="serverPort" type="text" inputmode="numeric" value="8080" placeholder="Port (vd: 8080)" />
                  <button type="submit">Lưu Socket Server</button>
                </form>
                <div class="status-line" id="socketStatus" aria-live="polite"></div>
              </section>
            </div>
          </div>
        </section>
        <section class="panel panel-memory">
          <div class="panel-head">
            <h2>Memory</h2>
          </div>
          <div class="stack">
            <div class="meter-card">
              <div class="meter-head"><span>Heap usage</span><strong id="heapUsedPct">-</strong></div>
              <div class="meter">
                <div class="meter-fill" id="heapUsedFill"></div>
              </div>
              <div class="mini-grid">
                <div><span>Used</span><strong id="heapUsed">-</strong></div>
                <div><span>Free</span><strong id="freeHeap">-</strong></div>
                <div><span>Total</span><strong id="heapTotal">-</strong></div>
                <div><span>Largest block</span><strong id="largestHeapBlock">-</strong></div>
              </div>
            </div>
            <div class="meter-card">
              <div class="meter-head"><span>Flash usage</span><strong id="flashUsedPct">-</strong></div>
              <div class="meter">
                <div class="meter-fill warm" id="flashUsedFill"></div>
              </div>
              <div class="mini-grid">
                <div><span>Used</span><strong id="flashUsed">-</strong></div>
                <div><span>Free</span><strong id="flashFree">-</strong></div>
                <div><span>Total</span><strong id="flashTotal">-</strong></div>
              </div>
            </div>
          </div>
        </section>

        <section class="panel panel-temp">
          <div class="panel-head">
            <h2>Temperature Realtime</h2>
            <div class="legend">
              <span><i class="swatch t"></i>DS18B20</span>
            </div>
          </div>
          <div class="chart-meta">
            <span id="tempRange">Window: -</span>
            <span id="tempStats">Current: - | Min: - | Max: -</span>
          </div>
          <canvas id="tempChart" width="1080" height="280"></canvas>
        </section>
      </div>

      <section class="panel panel-wide" id="accelPanel">
        <div class="panel-head">
          <h2>Acceleration RMS</h2>
          <div class="trend-head-tools">
            <div class="legend">
              <span><i class="swatch x"></i>X axis</span>
              <span><i class="swatch y"></i>Y axis</span>
              <span><i class="swatch z"></i>Z axis</span>
            </div>
          </div>
        </div>
        <div class="chart-meta">
          <span id="waveRange">Capture time: -</span>
          <span id="waveStats">RMS: X - | Y - | Z -</span>
        </div>
        <canvas id="accelChart" width="1080" height="240"></canvas>
      </section>

      <section class="panel panel-wide" id="velocityPanel">
        <div class="panel-head">
          <h2>Velocity RMS</h2>
          <div class="legend">
            <span><i class="swatch x"></i>Radial-H</span>
            <span><i class="swatch y"></i>Axial-A</span>
            <span><i class="swatch z"></i>Radial-V</span>
          </div>
        </div>
        <div class="chart-meta">
          <span id="velocityRange">Capture time: -</span>
          <span id="velocityStats">VRMS: X - | Y - | Z -</span>
        </div>
        <canvas id="velocityChart" width="1080" height="220"></canvas>
      </section>

      <section class="panel panel-wide" id="displacementPanel">
        <div class="panel-head">
          <h2>Biên độ chuyển động</h2>
          <div class="legend">
            <span><i class="swatch x"></i>Radial-H</span>
            <span><i class="swatch y"></i>Axial-A</span>
            <span><i class="swatch z"></i>Radial-V</span>
          </div>
        </div>
        <div class="chart-meta">
          <span id="displacementRange">Capture time: -</span>
          <span id="displacementStats">DRMS: X - | Y - | Z -</span>
        </div>
        <canvas id="displacementChart" width="1080" height="220"></canvas>
      </section>

      <section class="panel panel-wide" id="fftPanel">
        <div class="panel-head">
          <h2>RMS Spectrum</h2>
          <div class="legend">
            <span><i class="swatch x"></i>Radial-H</span>
            <span><i class="swatch y"></i>Axial-A</span>
            <span><i class="swatch z"></i>Radial-V</span>
          </div>
        </div>
        <div class="fft-grid">
          <div class="fft-card">
            <div class="chart-meta">
              <span class="fft-axis-tag fft-axis-tag-x">Radial-H</span>
              <span class="fft-peak-readout">Energy <strong id="fftXPeak">-</strong></span>
            </div>
            <canvas id="fftXChart" width="340" height="220"></canvas>
          </div>
          <div class="fft-card">
            <div class="chart-meta">
              <span class="fft-axis-tag fft-axis-tag-y">Axial-A</span>
              <span class="fft-peak-readout">Energy <strong id="fftYPeak">-</strong></span>
            </div>
            <canvas id="fftYChart" width="340" height="220"></canvas>
          </div>
          <div class="fft-card">
            <div class="chart-meta">
              <span class="fft-axis-tag fft-axis-tag-z">Radial-V</span>
              <span class="fft-peak-readout">Energy <strong id="fftZPeak">-</strong></span>
            </div>
            <canvas id="fftZChart" width="340" height="220"></canvas>
          </div>
        </div>
      </section>

    </main>
  </div>

  <div class="modal-overlay hidden" id="dataPackagesModal" role="dialog" aria-modal="true" aria-labelledby="dataPackagesTitle">
    <div class="modal-card modal-card-lg">
      <div class="modal-head">
        <h2 id="dataPackagesTitle">Data packages setup</h2>
        <button class="modal-close" id="dataPackagesCloseBtn" type="button" aria-label="Close">×</button>
      </div>
      <div class="modal-body">
        <form id="dataPackagesForm" class="stack">
          <div class="package-grid">
            <section class="package-card package-card-telemetry">
              <div class="package-config">
                <div class="package-head">
                  <h3>Telemetry package</h3>
                  <label class="toggle-control">
                    <input type="checkbox" id="pkgTelemetryEnabled" checked />
                    <span class="toggle-ui" aria-hidden="true"></span>
                    <span class="toggle-text">Enable</span>
                  </label>
                </div>
                <div class="interval-inline">
                  <label for="pkgTelemetryIntervalSec">Send interval</label>
                  <div class="interval-control">
                    <input id="pkgTelemetryIntervalSec" type="number" min="10" max="3600" step="1" value="10" required />
                    <span class="interval-unit">s</span>
                  </div>
                </div>
                <div class="checkbox-grid">
                  <label><input type="checkbox" checked disabled aria-disabled="true" /> deviceId (required)</label>
                  <label><input type="checkbox" checked disabled aria-disabled="true" /> uuid (required)</label>
                  <label><input type="checkbox" checked disabled aria-disabled="true" /> telemetryUuid (required)</label>
                  <label><input type="checkbox" checked disabled aria-disabled="true" /> available (required)</label>
                  <label><input type="checkbox" checked disabled aria-disabled="true" /> sample_count (required)</label>
                  <label><input type="checkbox" checked disabled aria-disabled="true" /> sample_rate_hz (required)</label>
                  <label><input type="checkbox" checked disabled aria-disabled="true" /> lsb_per_g (required)</label>
                  <label><input type="checkbox" id="pkgVibration" checked /> vibration</label>
                  <label><input type="checkbox" id="pkgTemperature" checked /> temperature</label>
                  <label><input type="checkbox" id="pkgAx" checked /> ax</label>
                  <label><input type="checkbox" id="pkgAy" checked /> ay</label>
                  <label><input type="checkbox" id="pkgAz" checked /> az</label>
                  <label><input type="checkbox" id="pkgSignal" checked /> signal</label>
                </div>
              </div>
              <div class="package-example">
                <div class="example-head">
                  <strong>device:telemetry</strong>
                </div>
                <pre id="telemetryExampleJson" class="example-json"></pre>
              </div>
            </section>

            <section class="package-card package-card-heartbeat">
              <div class="package-config">
                <div class="package-head">
                  <h3>Heartbeat package</h3>
                  <label class="toggle-control">
                    <input type="checkbox" id="pkgConnectionEnabled" checked />
                    <span class="toggle-ui" aria-hidden="true"></span>
                    <span class="toggle-text">Enable</span>
                  </label>
                </div>
                <div class="interval-inline">
                  <label for="pkgConnectionIntervalSec">Send interval</label>
                  <div class="interval-control">
                    <input id="pkgConnectionIntervalSec" type="number" min="10" max="3600" step="1" value="30" required />
                    <span class="interval-unit">s</span>
                  </div>
                </div>
              </div>
              <div class="package-example">
                <div class="example-head">
                  <strong>device:heartbeat</strong>
                </div>
                <pre id="connectionExampleJson" class="example-json"></pre>
              </div>
            </section>

            <section class="package-card package-card-spectrum">
              <div class="package-config">
                <div class="package-head">
                  <h3>Spectrum packages</h3>
                </div>
                <p class="status-line">Linked to Telemetry cycle (no separate timer).</p>
                <div class="checkbox-grid">
                  <label class="spectrum-item">
                    <input type="checkbox" id="pkgSpectrumX" checked />
                    <span class="spectrum-label">
                      <span class="spectrum-axis-name axis-x"><i class="swatch x"></i>x_spectrum</span>
                      <small>device:telemetry:xspectrum</small>
                    </span>
                  </label>
                  <label class="spectrum-item">
                    <input type="checkbox" id="pkgSpectrumY" checked />
                    <span class="spectrum-label">
                      <span class="spectrum-axis-name axis-y"><i class="swatch y"></i>y_spectrum</span>
                      <small>device:telemetry:yspectrum</small>
                    </span>
                  </label>
                  <label class="spectrum-item">
                    <input type="checkbox" id="pkgSpectrumZ" checked />
                    <span class="spectrum-label">
                      <span class="spectrum-axis-name axis-z"><i class="swatch z"></i>z_spectrum</span>
                      <small>device:telemetry:zspectrum</small>
                    </span>
                  </label>
                </div>
              </div>
              <div class="package-example">
                <div class="example-head">
                  <strong>device:telemetry:*spectrum</strong>
                </div>
                <pre id="spectrumExampleJson" class="example-json"></pre>
              </div>
            </section>

            <section class="package-card package-card-metadata">
              <div class="package-config">
                <div class="package-head">
                  <h3>Metadata package</h3>
                  <label class="toggle-control">
                    <input type="checkbox" id="pkgMetadataEnabled" checked />
                    <span class="toggle-ui" aria-hidden="true"></span>
                    <span class="toggle-text">Enable</span>
                  </label>
                </div>
                <div class="interval-inline">
                  <label for="pkgMetadataIntervalSec">Send interval</label>
                  <div class="interval-control">
                    <input id="pkgMetadataIntervalSec" type="number" min="10" max="3600" step="1" value="60" required />
                    <span class="interval-unit">s</span>
                  </div>
                </div>
                <div class="checkbox-grid">
                  <label><input type="checkbox" id="pkgMetaFirmware" checked /> version_firmware</label>
                  <label><input type="checkbox" id="pkgMetaSensor" checked /> sensorVersion</label>
                  <label><input type="checkbox" id="pkgMetaSite" checked /> site</label>
                  <label><input type="checkbox" id="pkgMetaZone" checked /> zone</label>
                  <label><input type="checkbox" id="pkgMetaUuid" checked /> uuid</label>
                  <label><input type="checkbox" id="pkgMetaDeviceId" checked /> deviceId</label>
                </div>
                <div class="metadata-value-grid">
                  <label for="pkgMetaSensorValue">
                    <span>sensorVersion value</span>
                    <input id="pkgMetaSensorValue" type="text" maxlength="63" placeholder="1.1.0" />
                  </label>
                  <label for="pkgMetaSiteValue">
                    <span>site value</span>
                    <input id="pkgMetaSiteValue" type="text" maxlength="63" placeholder="s9-site-1774410483072" />
                  </label>
                  <label for="pkgMetaZoneValue">
                    <span>zone value</span>
                    <input id="pkgMetaZoneValue" type="text" maxlength="63" placeholder="rollout" />
                  </label>
                </div>
              </div>
              <div class="package-example">
                <div class="example-head">
                  <strong>device:metadata</strong>
                </div>
                <pre id="metadataExampleJson" class="example-json"></pre>
              </div>
            </section>
          </div>
          <div class="modal-actions">
            <button type="button" class="ghost" id="dataPackagesCancelBtn">Cancel</button>
            <button type="submit">Save packages</button>
          </div>
        </form>
        <div class="status-line" id="dataPackagesStatus" aria-live="polite"></div>
      </div>
    </div>
  </div>

  <script id="inlineJsSlot">
    let latestStatusSeq = 0;
let latestStatusSnapshot = null;
let latestFrameSeq = -1;
let terminalCursor = 0;
let terminalLogText = "";
let lastTerminalFetchMs = 0;
let lastCaptureRequestMs = 0;
let pollTimer = null;
let terminalPollTimer = null;
let otaUploadInFlight = false;
let otaUploadProgressPct = 0;

const accelHistory = [];
const velocityHistory = [];
const displacementHistory = [];
const accelHistoryLimit = 80;
const velocityHistoryLimit = 80;
const displacementHistoryLimit = 80;
const velocityRmsMinYAxisMms = 0.1;
const displacementRmsMinYAxisUm = 1;
const accelTrendModes = Object.freeze({
  rms: "rms",
});
let accelTrendMode = accelTrendModes.rms;
const tempHistory = [];
const tempHistoryLimit = 200;
const tempVisiblePoints = 100;
const GRAVITY_MPS2 = 9.80665;
const accelYAxisLimitMps2 = 8 * GRAVITY_MPS2;
const accelRmsMinYAxisMps2 = 0.5;
const fftRmsYAxisDefaultMaxMps2 = 160;
const fftRmsYAxisMinAutoMaxMps2 = 0.5;
const displacementRmsBandMinHz = 2;
const displacementRmsBandMaxHz = 500;
const velocityRmsBandMinHz = 10;
const velocityRmsBandMaxHz = 1000;
// Reusable test switch:
// - false => hide FFT/Spectrum on web and inspect spectrum only via Serial terminal logs.
// - true  => show FFT/Spectrum charts normally again.
const ENABLE_WEB_SPECTRUM = true;
// Reusable stability test switch:
// - false => do not request /api/frame from ESP, UI uses /api/status only.
// - true  => enable frame fetch and chart rendering.
const ENABLE_FRAME_FETCH = true;
// Reusable stability test switch:
// - false => disable background auto capture requests from web.
// - true  => allow periodic auto capture requests.
const ENABLE_AUTO_CAPTURE = false;
// Reusable stability test switch:
// - false => disable ALL web polling requests (/api/status and /api/frame).
// - true  => allow polling loop to query firmware APIs.
const ENABLE_STATUS_POLL = true;
const ENABLE_WEB_TERMINAL = false;
const DEFAULT_SOCKET_SERVER_IP = "192.168.225.27";
const DEFAULT_SOCKET_SERVER_PORT = "8080";
const TERMINAL_POLL_INTERVAL_MS = 900;
const TERMINAL_MAX_LINES = 300;
const chartFont = "\"IBM Plex Sans\", \"Segoe UI\", sans-serif";
const isLocalPreviewHost = ["localhost", "127.0.0.1", "::1"].includes(window.location.hostname);
const mockQuery = new URLSearchParams(window.location.search).get("mock");
const forceMockMode = mockQuery === "1";
const disableMockMode = mockQuery === "0";
let mockMode = forceMockMode || (isLocalPreviewHost && !disableMockMode);
const mockState = {
  seq: 0,
  frameCounter: 0,
  bootMs: Date.now(),
  tempC: 22.4,
};
let tempUPlot = null;
let tempUPlotContainer = null;
let accelUPlot = null;
let accelUPlotContainer = null;
const accelPlotState = {
  xs: [],
  ysX: [],
  ysY: [],
  ysZ: [],
  hoverIdx: -1,
};
const fftUPlots = {
  fftXChart: null,
  fftYChart: null,
  fftZChart: null,
};
const fftUPlotContainers = {
  fftXChart: null,
  fftYChart: null,
  fftZChart: null,
};
const tempView = {
  autoFollow: true,
  startIdx: 0,
  isPanning: false,
  panStartPx: 0,
  panStartMin: 0,
  panStartMax: 0,
};
const tempDomain = {
  minX: 0,
  maxX: 0,
};
const tempPlotState = {
  xs: [],
  ys: [],
  hoverIdx: -1,
};
let dataPackagesModalOpen = false;
let dataPackagesHydrated = false;

function initAlpineBridge() {
  if (!window.Alpine || typeof window.Alpine.store !== "function") {
    return;
  }
  if (!window.Alpine.store("dashboard")) {
    window.Alpine.store("dashboard", {
      liveText: "Đang đồng bộ",
      mode: "runtime",
    });
  }
}

document.addEventListener("alpine:init", initAlpineBridge);

function getTempChartNodes() {
  return {
    host: document.getElementById("tempChartHost"),
    canvas: document.getElementById("tempChart"),
    tooltip: document.getElementById("tempMarkerTooltip"),
  };
}

function getChartNodes(baseId) {
  return {
    host: document.getElementById(`${baseId}Host`),
    canvas: document.getElementById(baseId),
  };
}

function hideUPlotWithFallback(plot, baseId) {
  const { canvas } = getChartNodes(baseId);
  if (plot?.root) {
    plot.root.style.display = "none";
  }
  if (canvas) {
    canvas.style.display = "block";
  }
}

function hideTempUPlot() {
  const { canvas, tooltip } = getTempChartNodes();
  if (tempUPlot?.root) {
    tempUPlot.root.style.display = "none";
  }
  if (canvas) {
    canvas.style.display = "block";
  }
  if (tooltip) {
    tooltip.style.display = "none";
  }
}

function updateTempMarkerTooltip(index) {
  const { tooltip } = getTempChartNodes();
  if (!tooltip || !tempUPlot || !tempPlotState.xs.length) {
    return;
  }
  if (index < 0 || index >= tempPlotState.xs.length) {
    tooltip.style.display = "none";
    return;
  }

  const xVal = tempPlotState.xs[index];
  const yVal = tempPlotState.ys[index];
  if (!Number.isFinite(xVal) || !Number.isFinite(yVal)) {
    tooltip.style.display = "none";
    return;
  }

  const px = tempUPlot.valToPos(xVal, "x", true);
  const py = tempUPlot.valToPos(yVal, "y", true);
  const left = tempUPlot.bbox.left + px;
  const top = tempUPlot.bbox.top + py;
  tooltip.textContent = `${yVal.toFixed(2)} °C @ ${Math.round(xVal)} s`;
  tooltip.style.left = `${left}px`;
  tooltip.style.top = `${top}px`;
  tooltip.style.display = "block";
}

function updateWaveStatsFromIndex(index, isCurrent = false) {
  const xs = accelPlotState.xs;
  const ysX = accelPlotState.ysX;
  const ysY = accelPlotState.ysY;
  const ysZ = accelPlotState.ysZ;
  if (!xs.length || index < 0 || index >= xs.length) {
    setText("waveStats", `${getAccelTrendLabel()}: X - | Y - | Z -`);
    setText("displacementStats", "DRMS: X - | Y - | Z -");
    return;
  }
  const prefix = isCurrent ? getAccelTrendLabel() : `At ${Math.round(xs[index])} ms`;
  setText(
    "waveStats",
    `${prefix}: X ${ysX[index].toFixed(2)} | Y ${ysY[index].toFixed(2)} | Z ${ysZ[index].toFixed(2)} m/s²`,
  );
}

function ensureAccelUPlot() {
  if (!window.uPlot) {
    return null;
  }

  const { host, canvas } = getChartNodes("accelChart");
  if (!host) {
    return null;
  }
  if (!accelUPlotContainer) {
    accelUPlotContainer = document.createElement("div");
    accelUPlotContainer.id = "accelUPlotCanvas";
    accelUPlotContainer.style.width = "100%";
    accelUPlotContainer.style.height = "100%";
    host.appendChild(accelUPlotContainer);
  }

  const width = Math.max(Math.floor(host.clientWidth || canvas?.clientWidth || 900), 260);
  const height = Math.max(Math.floor(host.clientHeight || 220), 170);
  if (!accelUPlot) {
    accelUPlot = new window.uPlot({
      width,
      height,
      padding: [8, 10, 8, 10],
      legend: { show: false },
      cursor: { drag: { x: false, y: false } },
      scales: {
        x: { time: false, auto: false },
        y: { auto: false, range: [-accelYAxisLimitMps2, accelYAxisLimitMps2] },
      },
      axes: [
        {
          stroke: "#8fa3c6",
          grid: { stroke: "rgba(159,176,205,0.12)", width: 1 },
          values: (u, vals) => vals.map(() => ""),
        },
        {
          stroke: "#8fa3c6",
          grid: { stroke: "rgba(159,176,205,0.12)", width: 1 },
          values: (u, vals) => vals.map((v) => `${Number(v).toFixed(2)} m/s²`),
        },
      ],
      series: [
        {},
        { label: "X", stroke: "#58d1ff", width: 1.6 },
        { label: "Y", stroke: "#7ae582", width: 1.6 },
        { label: "Z", stroke: "#ffbf69", width: 1.6 },
      ],
      hooks: {
        setCursor: [
          (u) => {
            const idx = u.cursor?.idx;
            if (typeof idx === "number" && idx >= 0) {
              accelPlotState.hoverIdx = idx;
              updateWaveStatsFromIndex(idx, false);
              return;
            }
            accelPlotState.hoverIdx = -1;
            if (accelPlotState.xs.length) {
              updateWaveStatsFromIndex(accelPlotState.xs.length - 1, true);
            }
          },
        ],
      },
    }, [[], [], [], []], accelUPlotContainer);
  } else {
    accelUPlot.setSize({ width, height });
  }

  if (canvas) {
    canvas.style.display = "none";
  }
  if (accelUPlot.root) {
    accelUPlot.root.style.display = "block";
  }
  return accelUPlot;
}

function renderAccelWithUPlot(seriesX, seriesY, seriesZ) {
  const plot = ensureAccelUPlot();
  if (!plot) {
    return false;
  }
  if (seriesX.length < 2 || seriesY.length < 2 || seriesZ.length < 2) {
    return false;
  }
  const xs = seriesX.map((point) => point.x);
  const ysX = seriesX.map((point) => point.y);
  const ysY = seriesY.map((point) => point.y);
  const ysZ = seriesZ.map((point) => point.y);
  accelPlotState.xs = xs;
  accelPlotState.ysX = ysX;
  accelPlotState.ysY = ysY;
  accelPlotState.ysZ = ysZ;
  plot.setData([xs, ysX, ysY, ysZ]);
  plot.setScale("x", { min: xs[0], max: xs[xs.length - 1] });
  plot.setScale("y", { min: -accelYAxisLimitMps2, max: accelYAxisLimitMps2 });
  if (accelPlotState.hoverIdx >= 0 && accelPlotState.hoverIdx < xs.length) {
    updateWaveStatsFromIndex(accelPlotState.hoverIdx, false);
  } else {
    updateWaveStatsFromIndex(xs.length - 1, true);
  }
  return true;
}

function ensureFftUPlot(baseId, color) {
  if (!window.uPlot) {
    return null;
  }

  const { host, canvas } = getChartNodes(baseId);
  if (!host) {
    return null;
  }
  if (!fftUPlotContainers[baseId]) {
    const container = document.createElement("div");
    container.id = `${baseId}UPlotCanvas`;
    container.style.width = "100%";
    container.style.height = "100%";
    host.appendChild(container);
    fftUPlotContainers[baseId] = container;
  }

  const width = Math.max(Math.floor(host.clientWidth || canvas?.clientWidth || 320), 220);
  const height = Math.max(Math.floor(host.clientHeight || 190), 150);
  if (!fftUPlots[baseId]) {
    fftUPlots[baseId] = new window.uPlot({
      width,
      height,
      padding: [8, 10, 8, 10],
      legend: { show: false },
      cursor: { drag: { x: false, y: false } },
      scales: {
        x: { time: false, auto: false },
        y: { auto: false, range: [0, 1] },
      },
      axes: [
        {
          stroke: "#8fa3c6",
          grid: { stroke: "rgba(159,176,205,0.12)", width: 1 },
          values: (u, vals) => vals.map((v) => `${Math.round(v)} Hz`),
        },
        {
          stroke: "#8fa3c6",
          grid: { stroke: "rgba(159,176,205,0.12)", width: 1 },
          values: (u, vals) => vals.map((v) => `${Number(v).toFixed(2)}`),
        },
      ],
      series: [
        {},
        { label: baseId, stroke: color, width: 1.25 },
      ],
    }, [[], []], fftUPlotContainers[baseId]);
  } else {
    fftUPlots[baseId].setSize({ width, height });
  }

  if (canvas) {
    canvas.style.display = "none";
  }
  if (fftUPlots[baseId].root) {
    fftUPlots[baseId].root.style.display = "block";
  }
  return fftUPlots[baseId];
}

function renderFftWithUPlot(baseId, bars, xMax, yMax, color) {
  const plot = ensureFftUPlot(baseId, color);
  if (!plot) {
    return false;
  }
  if (!bars.length) {
    return false;
  }
  const xs = bars.map((bar) => bar.x);
  const ys = bars.map((bar) => bar.y);
  if (xs.length < 2 || ys.length < 2) {
    return false;
  }
  plot.setData([xs, ys]);
  plot.setScale("x", { min: 0, max: xMax });
  plot.setScale("y", { min: 0, max: yMax });
  return true;
}

function ensureTempUPlot(yMin, yMax) {
  if (!window.uPlot) {
    return null;
  }

  const { host, canvas } = getTempChartNodes();
  if (!host) {
    return null;
  }

  if (!tempUPlotContainer) {
    tempUPlotContainer = document.createElement("div");
    tempUPlotContainer.id = "tempUPlotCanvas";
    tempUPlotContainer.style.width = "100%";
    tempUPlotContainer.style.height = "100%";
    host.appendChild(tempUPlotContainer);
  }

  const width = Math.max(Math.floor(host.clientWidth || canvas?.clientWidth || 720), 260);
  const height = Math.max(Math.floor(host.clientHeight || 250), 180);

  if (!tempUPlot) {
    tempUPlot = new window.uPlot({
      width,
      height,
      padding: [8, 10, 8, 10],
      legend: { show: false },
      cursor: { drag: { x: false, y: false } },
      scales: {
        x: { time: false, auto: false },
        y: { auto: false, range: [yMin, yMax] },
      },
      axes: [
        {
          stroke: "#8fa3c6",
          grid: { stroke: "rgba(159,176,205,0.12)", width: 1 },
          values: (u, vals) => vals.map((v) => `${Math.round(v)} s`),
        },
        {
          stroke: "#8fa3c6",
          grid: { stroke: "rgba(159,176,205,0.12)", width: 1 },
          values: (u, vals) => vals.map((v) => `${Number(v).toFixed(1)} °C`),
        },
      ],
      series: [
        {},
        {
          label: "Temp",
          stroke: "#ff8c69",
          width: 2,
          points: {
            show: true,
            size: 5,
            width: 1,
            stroke: "#ffd3c5",
            fill: "#ff8c69",
          },
        },
      ],
      hooks: {
        setCursor: [
          (u) => {
            const idx = u.cursor?.idx;
            if (typeof idx === "number" && idx >= 0) {
              tempPlotState.hoverIdx = idx;
              updateTempMarkerTooltip(idx);
              return;
            }
            tempPlotState.hoverIdx = -1;
            updateTempMarkerTooltip(-1);
          },
        ],
      },
    }, [[], []], tempUPlotContainer);
    bindTempPanHandlers();
  } else {
    tempUPlot.setSize({ width, height });
  }

  if (canvas) {
    canvas.style.display = "none";
  }
  if (tempUPlot.root) {
    tempUPlot.root.style.display = "block";
  }
  return tempUPlot;
}

function findTempStartIndexByX(points, xValue) {
  if (!points.length) {
    return 0;
  }
  for (let i = 0; i < points.length; i += 1) {
    if (points[i].x >= xValue) {
      return i;
    }
  }
  return Math.max(points.length - 1, 0);
}

function syncTempViewWindow(points) {
  const total = points.length;
  if (!total) {
    return { startIdx: 0, endIdx: 0 };
  }
  const maxStart = Math.max(0, total - tempVisiblePoints);
  if (tempView.autoFollow) {
    tempView.startIdx = maxStart;
  } else {
    tempView.startIdx = Math.min(Math.max(tempView.startIdx, 0), maxStart);
  }
  const endIdx = Math.min(total - 1, tempView.startIdx + tempVisiblePoints - 1);
  return { startIdx: tempView.startIdx, endIdx };
}

function bindTempPanHandlers() {
  if (!tempUPlot?.over) {
    return;
  }

  tempUPlot.over.style.cursor = "grab";
  tempUPlot.over.addEventListener("pointerdown", (event) => {
    if (event.button !== 0 || !tempHistory.length) {
      return;
    }
    tempView.isPanning = true;
    tempView.autoFollow = false;
    tempView.panStartPx = event.clientX;
    tempView.panStartMin = Number(tempUPlot.scales.x.min || 0);
    tempView.panStartMax = Number(tempUPlot.scales.x.max || 0);
    tempUPlot.over.style.cursor = "grabbing";
    tempUPlot.over.setPointerCapture(event.pointerId);
    event.preventDefault();
  });

  tempUPlot.over.addEventListener("pointermove", (event) => {
    if (!tempView.isPanning || !tempHistory.length) {
      return;
    }
    const dx = event.clientX - tempView.panStartPx;
    const bboxWidth = Math.max(tempUPlot.bbox.width || 1, 1);
    const windowRange = tempView.panStartMax - tempView.panStartMin;
    const shift = (-dx / bboxWidth) * windowRange;
    let nextMin = tempView.panStartMin + shift;
    let nextMax = tempView.panStartMax + shift;
    const fullMin = tempDomain.minX;
    const fullMax = tempDomain.maxX;

    if (nextMin < fullMin) {
      nextMax += fullMin - nextMin;
      nextMin = fullMin;
    }
    if (nextMax > fullMax) {
      nextMin -= nextMax - fullMax;
      nextMax = fullMax;
    }
    if (nextMin < fullMin) {
      nextMin = fullMin;
    }
    if (nextMax > fullMax) {
      nextMax = fullMax;
    }
    if (nextMax <= nextMin) {
      nextMax = nextMin + 1;
    }

    tempUPlot.setScale("x", { min: nextMin, max: nextMax });
    tempView.startIdx = findTempStartIndexByX(tempHistory, nextMin);
  });

  const stopPan = () => {
    if (!tempView.isPanning) {
      return;
    }
    tempView.isPanning = false;
    tempUPlot.over.style.cursor = "grab";
    const currentMax = Number(tempUPlot.scales.x.max || 0);
    if (Math.abs(currentMax - tempDomain.maxX) <= 0.5) {
      tempView.autoFollow = true;
    }
  };

  tempUPlot.over.addEventListener("pointerup", stopPan);
  tempUPlot.over.addEventListener("pointercancel", stopPan);
  tempUPlot.over.addEventListener("pointerleave", () => {
    if (tempView.isPanning) {
      stopPan();
    }
  });
}

function renderTempWithUPlot(points, yMin, yMax) {
  const plot = ensureTempUPlot(yMin, yMax);
  if (!plot) {
    return false;
  }

  const xs = points.map((point) => point.x);
  const ys = points.map((point) => point.y);
  if (xs.length < 2 || ys.length < 2) {
    return false;
  }
  tempPlotState.xs = xs;
  tempPlotState.ys = ys;

  tempDomain.minX = xs[0];
  tempDomain.maxX = xs[xs.length - 1];
  const { startIdx, endIdx } = syncTempViewWindow(points);
  const viewMin = xs[startIdx];
  const viewMax = xs[endIdx];

  plot.setData([xs, ys]);
  plot.setScale("x", { min: viewMin, max: viewMax });
  plot.setScale("y", { min: yMin, max: yMax });
  if (tempPlotState.hoverIdx >= 0) {
    updateTempMarkerTooltip(tempPlotState.hoverIdx);
  }
  return true;
}

function randomNoise(scale = 1) {
  return (Math.random() * 2 - 1) * scale;
}

function createMockStatus() {
  mockState.seq += 1;
  const uptimeSec = Math.floor((Date.now() - mockState.bootMs) / 1000);
  mockState.tempC += randomNoise(0.025);
  mockState.tempC = Math.max(21, Math.min(30, mockState.tempC));

  const heapTotal = 327680;
  const freeHeap = 26800 + Math.round(Math.abs(Math.sin(mockState.seq * 0.18)) * 6200);
  const flashTotal = 4 * 1024 * 1024;
  const flashUsed = 366800 + Math.round(Math.abs(Math.sin(mockState.seq * 0.09)) * 2800);
  const flashFree = flashTotal - flashUsed;
  const rssiDbm = -48 - Math.round(Math.abs(Math.sin(mockState.seq * 0.13)) * 10);

  return {
    seq: mockState.seq,
    uptime_sec: uptimeSec,
    wifi_mode: "STA",
    sta_connected: true,
    sta_ip: "192.168.224.82",
    sta_rssi_dbm: rssiDbm,
    sta_signal_quality: rssiDbm > -55 ? "Excellent" : "Good",
    sta_target_ssid: "LiveServer-Demo",
    socket_server: `${DEFAULT_SOCKET_SERVER_IP}:${DEFAULT_SOCKET_SERVER_PORT}`,
    socket_connected: true,
    socket_device_id: "ESP8266-123456",
    version_firmware: "1.0.0",
    sensor_version: "1.1.0",
    metadata_site: "s9-site-1774410483072",
    metadata_zone: "rollout",
    pkg_telemetry_enabled: true,
    pkg_connection_enabled: true,
    pkg_metadata_enabled: true,
    pkg_telemetry_interval_sec: 10,
    pkg_connection_interval_sec: 30,
    pkg_metadata_interval_sec: 60,
    pkg_vibration: true,
    pkg_temperature: true,
    pkg_ax: true,
    pkg_ay: true,
    pkg_az: true,
    pkg_signal: true,
    pkg_spectrum_x: true,
    pkg_spectrum_y: true,
    pkg_spectrum_z: true,
    pkg_meta_firmware: true,
    pkg_meta_sensor: true,
    pkg_meta_site: true,
    pkg_meta_zone: true,
    pkg_meta_uuid: true,
    pkg_meta_device_id: true,
    firmware_name: "ESP-123456",
    ap_ip: "-",
    reset_reason: 0,
    uuid: "MOCK-ESP8266-UI-PREVIEW",
    sensor_online: true,
    frame_fs: 3200 + Math.sin(mockState.seq * 0.11) * 40,
    sample_count: 256,
    temp_c: mockState.tempC,
    temp_text: `${mockState.tempC.toFixed(2)} °C`,
    calibration_done: true,
    calibration_pending: false,
    calibration_in_progress: false,
    capture_pending: false,
    capture_in_progress: false,
    frame_ready: true,
    accel_g: [
      0.06 + randomNoise(0.005),
      0.03 + randomNoise(0.005),
      1.0 + randomNoise(0.007),
    ],
    heap_total: heapTotal,
    free_heap: freeHeap,
    largest_heap_block: Math.max(freeHeap - 7000, 9000),
    flash_total: flashTotal,
    flash_used: flashUsed,
    flash_free: flashFree,
    ota_in_progress: false,
    ota_has_result: false,
    ota_last_success: false,
    ota_reboot_pending: false,
    ota_start_ms: 0,
    ota_end_ms: 0,
    ota_bytes_received: 0,
    ota_total_bytes: 0,
    ota_error: "",
  };
}

function stripSocketProtocol(value) {
  const raw = String(value || "").trim();
  return raw.replace(/^(https?:\/\/)/i, "");
}

function normalizeSocketServerPayload(value) {
  const raw = stripSocketProtocol(value);
  if (!raw) {
    return "";
  }
  return `http://${raw}`;
}

function splitSocketServer(value) {
  const raw = stripSocketProtocol(value).replace(/\/+$/, "");
  if (!raw) {
    return { ip: "", port: "" };
  }
  const [host, maybePort = ""] = raw.split(":");
  return {
    ip: host || "",
    port: maybePort || "",
  };
}

function clampPackageIntervalSec(value) {
  const num = Number(value);
  if (!Number.isFinite(num)) {
    return 10;
  }
  return Math.min(3600, Math.max(10, Math.round(num)));
}

function sanitizeMetadataText(value, fallback) {
  const raw = String(value ?? "").trim();
  if (!raw) {
    return String(fallback || "");
  }
  const printable = raw.replace(/[^\x20-\x7E]/g, "").trim();
  if (!printable) {
    return String(fallback || "");
  }
  return printable.slice(0, 63);
}

function toPrettyJson(data) {
  const inlineSpectrumArrays = [];
  const tokenPrefix = "__INLINE_SPECTRUM_ARRAY__";
  const tokenSuffix = "__";
  const tokenPattern = new RegExp(`"${tokenPrefix}(\\d+)${tokenSuffix}"`, "g");

  const pretty = JSON.stringify(
    data,
    (key, value) => {
      if (key.startsWith("spectrum") && Array.isArray(value)) {
        const token = `${tokenPrefix}${inlineSpectrumArrays.length}${tokenSuffix}`;
        inlineSpectrumArrays.push(`[${value.map((item) => JSON.stringify(item)).join(", ")}]`);
        return token;
      }
      return value;
    },
    2
  );

  return pretty.replace(tokenPattern, (match, indexText) => {
    const index = Number(indexText);
    if (!Number.isFinite(index) || !inlineSpectrumArrays[index]) {
      return match;
    }
    return inlineSpectrumArrays[index];
  });
}

function setFieldsetDisabled(ids, disabled) {
  ids.forEach((id) => {
    const node = document.getElementById(id);
    if (!node) {
      return;
    }
    node.disabled = disabled;
    node.setAttribute("aria-disabled", disabled ? "true" : "false");
  });
}

function syncDataPackagesControlState() {
  const telemetryOn = Boolean(document.getElementById("pkgTelemetryEnabled")?.checked);
  const connectionOn = Boolean(document.getElementById("pkgConnectionEnabled")?.checked);
  const metadataOn = Boolean(document.getElementById("pkgMetadataEnabled")?.checked);

  setFieldsetDisabled([
    "pkgTelemetryIntervalSec",
    "pkgVibration",
    "pkgTemperature",
    "pkgAx",
    "pkgAy",
    "pkgAz",
    "pkgSignal",
    "pkgSpectrumX",
    "pkgSpectrumY",
    "pkgSpectrumZ",
  ], !telemetryOn);

  setFieldsetDisabled(["pkgConnectionIntervalSec"], !connectionOn);

  setFieldsetDisabled([
    "pkgMetadataIntervalSec",
    "pkgMetaFirmware",
    "pkgMetaSensor",
    "pkgMetaSite",
    "pkgMetaZone",
    "pkgMetaUuid",
    "pkgMetaDeviceId",
    "pkgMetaSensorValue",
    "pkgMetaSiteValue",
    "pkgMetaZoneValue",
  ], !metadataOn);
}

function readDataPackagesConfigFromStatus(data) {
  const readBool = (key, fallback = true) => (typeof data[key] === "boolean" ? data[key] : fallback);
  return {
    telemetry: {
      enabled: readBool("pkg_telemetry_enabled", true),
      intervalSec: clampPackageIntervalSec(data.pkg_telemetry_interval_sec ?? data.pkg_interval_sec ?? 10),
      fields: {
        vibration: readBool("pkg_vibration", true),
        temperature: readBool("pkg_temperature", true),
        ax: readBool("pkg_ax", true),
        ay: readBool("pkg_ay", true),
        az: readBool("pkg_az", true),
        signal: readBool("pkg_signal", true),
        spectrumX: readBool("pkg_spectrum_x", true),
        spectrumY: readBool("pkg_spectrum_y", true),
        spectrumZ: readBool("pkg_spectrum_z", true),
      },
    },
    connection: {
      enabled: readBool("pkg_connection_enabled", true),
      intervalSec: clampPackageIntervalSec(data.pkg_connection_interval_sec ?? 30),
    },
    metadata: {
      enabled: readBool("pkg_metadata_enabled", true),
      intervalSec: clampPackageIntervalSec(data.pkg_metadata_interval_sec ?? 60),
      fields: {
        firmware: readBool("pkg_meta_firmware", true),
        sensor: readBool("pkg_meta_sensor", true),
        site: readBool("pkg_meta_site", true),
        zone: readBool("pkg_meta_zone", true),
        uuid: readBool("pkg_meta_uuid", true),
        deviceId: readBool("pkg_meta_device_id", true),
      },
      values: {
        versionFirmware: String(data.version_firmware || "1.0.0"),
        sensorVersion: String(data.sensor_version || "1.1.0"),
        site: String(data.metadata_site || "s9-site-1774410483072"),
        zone: String(data.metadata_zone || "rollout"),
        uuid: String(data.uuid || "ESP-UUID"),
        deviceId: String(data.socket_device_id || "esp-001"),
      },
    },
  };
}

function applyDataPackagesConfigToForm(config, force = false) {
  const modal = document.getElementById("dataPackagesModal");
  if (!modal) {
    return;
  }
  if (!force && dataPackagesModalOpen) {
    return;
  }
  const assignChecked = (id, checked) => {
    const node = document.getElementById(id);
    if (node && (force || document.activeElement !== node)) {
      node.checked = Boolean(checked);
    }
  };
  const assignValue = (id, value) => {
    const node = document.getElementById(id);
    if (node && (force || document.activeElement !== node)) {
      node.value = String(value);
    }
  };

  assignChecked("pkgTelemetryEnabled", config.telemetry.enabled);
  assignValue("pkgTelemetryIntervalSec", clampPackageIntervalSec(config.telemetry.intervalSec));
  assignChecked("pkgVibration", config.telemetry.fields.vibration);
  assignChecked("pkgTemperature", config.telemetry.fields.temperature);
  assignChecked("pkgAx", config.telemetry.fields.ax);
  assignChecked("pkgAy", config.telemetry.fields.ay);
  assignChecked("pkgAz", config.telemetry.fields.az);
  assignChecked("pkgSignal", config.telemetry.fields.signal);
  assignChecked("pkgSpectrumX", config.telemetry.fields.spectrumX);
  assignChecked("pkgSpectrumY", config.telemetry.fields.spectrumY);
  assignChecked("pkgSpectrumZ", config.telemetry.fields.spectrumZ);

  assignChecked("pkgConnectionEnabled", config.connection.enabled);
  assignValue("pkgConnectionIntervalSec", clampPackageIntervalSec(config.connection.intervalSec));

  assignChecked("pkgMetadataEnabled", config.metadata.enabled);
  assignValue("pkgMetadataIntervalSec", clampPackageIntervalSec(config.metadata.intervalSec));
  assignChecked("pkgMetaFirmware", config.metadata.fields.firmware);
  assignChecked("pkgMetaSensor", config.metadata.fields.sensor);
  assignChecked("pkgMetaSite", config.metadata.fields.site);
  assignChecked("pkgMetaZone", config.metadata.fields.zone);
  assignChecked("pkgMetaUuid", config.metadata.fields.uuid);
  assignChecked("pkgMetaDeviceId", config.metadata.fields.deviceId);
  assignValue("pkgMetaSensorValue", config.metadata.values.sensorVersion || "1.1.0");
  assignValue("pkgMetaSiteValue", config.metadata.values.site || "s9-site-1774410483072");
  assignValue("pkgMetaZoneValue", config.metadata.values.zone || "rollout");

  syncDataPackagesControlState();
  renderDataPackagesExamples();
  dataPackagesHydrated = true;
}

function collectDataPackagesFormValues() {
  const readChecked = (id) => Boolean(document.getElementById(id)?.checked);
  return {
    telemetry: {
      enabled: readChecked("pkgTelemetryEnabled"),
      intervalSec: clampPackageIntervalSec(document.getElementById("pkgTelemetryIntervalSec")?.value ?? 10),
      fields: {
        vibration: readChecked("pkgVibration"),
        temperature: readChecked("pkgTemperature"),
        ax: readChecked("pkgAx"),
        ay: readChecked("pkgAy"),
        az: readChecked("pkgAz"),
        signal: readChecked("pkgSignal"),
        spectrumX: readChecked("pkgSpectrumX"),
        spectrumY: readChecked("pkgSpectrumY"),
        spectrumZ: readChecked("pkgSpectrumZ"),
      },
    },
    connection: {
      enabled: readChecked("pkgConnectionEnabled"),
      intervalSec: clampPackageIntervalSec(document.getElementById("pkgConnectionIntervalSec")?.value ?? 30),
    },
    metadata: {
      enabled: readChecked("pkgMetadataEnabled"),
      intervalSec: clampPackageIntervalSec(document.getElementById("pkgMetadataIntervalSec")?.value ?? 60),
      fields: {
        firmware: readChecked("pkgMetaFirmware"),
        sensor: readChecked("pkgMetaSensor"),
        site: readChecked("pkgMetaSite"),
        zone: readChecked("pkgMetaZone"),
        uuid: readChecked("pkgMetaUuid"),
        deviceId: readChecked("pkgMetaDeviceId"),
      },
      values: {
        versionFirmware: sanitizeMetadataText(
          String(latestStatusSnapshot?.version_firmware ?? "1.0.0"),
          "1.0.0"
        ),
        sensorVersion: sanitizeMetadataText(document.getElementById("pkgMetaSensorValue")?.value, "1.1.0"),
        site: sanitizeMetadataText(document.getElementById("pkgMetaSiteValue")?.value, "s9-site-1774410483072"),
        zone: sanitizeMetadataText(document.getElementById("pkgMetaZoneValue")?.value, "rollout"),
        uuid: sanitizeMetadataText(document.getElementById("uuidText")?.textContent || "ESP-UUID", "ESP-UUID"),
        deviceId: sanitizeMetadataText(document.getElementById("socketDeviceId")?.value || "esp-001", "esp-001"),
      },
    },
  };
}

function renderDataPackagesExamples() {
  const values = collectDataPackagesFormValues();
  const metadataValues = values.metadata.values || {};
  const telemetryPayload = {
    deviceId: metadataValues.deviceId || "esp-001",
    uuid: metadataValues.uuid || "ESP-UUID",
    telemetryUuid: "A1B2C3D4-E5F6-5A0A-908F-B268200C7AE0",
    available: true,
    sample_count: 1024,
    sample_rate_hz: 3200,
    lsb_per_g: 256.0,
  };
  if (values.telemetry.fields.vibration) {
    telemetryPayload.vibration = 0.52;
  }
  if (values.telemetry.fields.temperature) {
    telemetryPayload.temperature = 33.1;
  }
  if (values.telemetry.fields.ax) {
    telemetryPayload.ax = 0.29;
  }
  if (values.telemetry.fields.ay) {
    telemetryPayload.ay = -0.11;
  }
  if (values.telemetry.fields.az) {
    telemetryPayload.az = 9.76;
  }
  if (values.telemetry.fields.signal) {
    telemetryPayload.signal = -62;
  }
  const spectrumBasePayload = {
    deviceId: telemetryPayload.deviceId,
    uuid: telemetryPayload.uuid,
    telemetryUuid: telemetryPayload.telemetryUuid,
    source_sample_count: 1024,
    sample_rate_hz: 3200,
    bin_count: 512,
    bin_hz: 3.125,
    value_scale: 256.0,
    magnitude_unit: "m/s2",
    data_format: "u16le",
    byte_length: 1024,
  };

  const connectionPayload = {
    heartbeat: true,
    socketConnected: true,
    staConnected: true,
    signal: -62,
    uptimeSec: 1802,
  };

  const metadataPayload = {};
  if (values.metadata.fields.firmware) {
    metadataPayload.version_firmware = metadataValues.versionFirmware || "1.0.0";
  }
  if (values.metadata.fields.sensor) {
    metadataPayload.sensorVersion = metadataValues.sensorVersion || "1.1.0";
  }
  if (values.metadata.fields.site) {
    metadataPayload.site = metadataValues.site || "s9-site-1774410483072";
  }
  if (values.metadata.fields.zone) {
    metadataPayload.zone = metadataValues.zone || "rollout";
  }
  if (values.metadata.fields.uuid) {
    metadataPayload.uuid = metadataValues.uuid || "ESP-UUID";
  }
  if (values.metadata.fields.deviceId) {
    metadataPayload.deviceId = metadataValues.deviceId || "esp-001";
  }

  const telemetryNode = document.getElementById("telemetryExampleJson");
  if (telemetryNode) {
    telemetryNode.textContent = values.telemetry.enabled
      ? toPrettyJson(telemetryPayload)
      : "// Disabled";
  }
  const connectionNode = document.getElementById("connectionExampleJson");
  if (connectionNode) {
    connectionNode.textContent = values.connection.enabled
      ? toPrettyJson(connectionPayload)
      : "// Disabled";
  }
  const metadataNode = document.getElementById("metadataExampleJson");
  if (metadataNode) {
    metadataNode.textContent = values.metadata.enabled
      ? toPrettyJson(metadataPayload)
      : "// Disabled";
  }
  const spectrumNode = document.getElementById("spectrumExampleJson");
  if (spectrumNode) {
    if (!values.telemetry.enabled) {
      spectrumNode.textContent = "// Disabled (Telemetry package is OFF)";
    } else {
      const spectrumBlocks = [];
      const appendSpectrumBlock = (eventName, axis) => {
        const eventPayload = {
          ...spectrumBasePayload,
          axis,
          data: "<binary attachment: u16le[512] = 1024 bytes>",
        };
        spectrumBlocks.push(`// ${eventName}\n${toPrettyJson(eventPayload)}`);
      };
      if (values.telemetry.fields.spectrumX) {
        appendSpectrumBlock("device:telemetry:xspectrum", "x");
      }
      if (values.telemetry.fields.spectrumY) {
        appendSpectrumBlock("device:telemetry:yspectrum", "y");
      }
      if (values.telemetry.fields.spectrumZ) {
        appendSpectrumBlock("device:telemetry:zspectrum", "z");
      }
      if (!spectrumBlocks.length) {
        spectrumNode.textContent = "// Enabled but no spectrum axis selected";
      } else {
        spectrumNode.textContent = spectrumBlocks.join("\n\n");
      }
    }
  }
}

function bindDataPackagesPreviewListeners() {
  const ids = [
    "pkgTelemetryEnabled",
    "pkgTelemetryIntervalSec",
    "pkgVibration",
    "pkgTemperature",
    "pkgAx",
    "pkgAy",
    "pkgAz",
    "pkgSignal",
    "pkgSpectrumX",
    "pkgSpectrumY",
    "pkgSpectrumZ",
    "pkgConnectionEnabled",
    "pkgConnectionIntervalSec",
    "pkgMetadataEnabled",
    "pkgMetadataIntervalSec",
    "pkgMetaFirmware",
    "pkgMetaSensor",
    "pkgMetaSite",
    "pkgMetaZone",
    "pkgMetaUuid",
    "pkgMetaDeviceId",
    "pkgMetaSensorValue",
    "pkgMetaSiteValue",
    "pkgMetaZoneValue",
  ];
  ids.forEach((id) => {
    document.getElementById(id)?.addEventListener("input", () => {
      syncDataPackagesControlState();
      renderDataPackagesExamples();
    });
    document.getElementById(id)?.addEventListener("change", () => {
      syncDataPackagesControlState();
      renderDataPackagesExamples();
    });
  });
}

function setDataPackagesModalVisible(visible) {
  const modal = document.getElementById("dataPackagesModal");
  if (!modal) {
    return;
  }
  dataPackagesModalOpen = visible;
  modal.classList.toggle("hidden", !visible);
  document.body.classList.toggle("modal-open", visible);
}

async function saveDataPackagesConfig(event) {
  event.preventDefault();
  const status = document.getElementById("dataPackagesStatus");
  const submitButton = event.target?.querySelector("button[type='submit']");
  const payload = collectDataPackagesFormValues();
  const telemetryCoreSelected = [
    payload.telemetry.fields.vibration,
    payload.telemetry.fields.temperature,
    payload.telemetry.fields.ax,
    payload.telemetry.fields.ay,
    payload.telemetry.fields.az,
  ].filter(Boolean).length;
  const spectrumSelected = [
    payload.telemetry.fields.spectrumX,
    payload.telemetry.fields.spectrumY,
    payload.telemetry.fields.spectrumZ,
  ].filter(Boolean).length;
  const metadataSelected = Object.values(payload.metadata.fields).filter(Boolean).length;
  const packageEnabledCount = [payload.telemetry.enabled, payload.connection.enabled, payload.metadata.enabled].filter(Boolean).length;

  if (packageEnabledCount === 0) {
    if (status) {
      status.className = "status-line error";
      status.textContent = "Phải bật ít nhất 1 package.";
    }
    return;
  }
  if (payload.telemetry.enabled && telemetryCoreSelected === 0 && spectrumSelected === 0) {
    if (status) {
      status.className = "status-line error";
      status.textContent = "Telemetry đang bật nên cần tối thiểu 1 field: vibration/temperature/ax/ay/az/x_spectrum/y_spectrum/z_spectrum.";
    }
    return;
  }
  if (payload.metadata.enabled && metadataSelected === 0) {
    if (status) {
      status.className = "status-line error";
      status.textContent = "Metadata đang bật nên cần tối thiểu 1 field.";
    }
    return;
  }

  if (status) {
    status.className = "status-line";
    status.textContent = "Đang lưu Data packages...";
  }
  if (submitButton) {
    submitButton.disabled = true;
    submitButton.classList.add("loading");
  }

  const body = new URLSearchParams({
    telemetry_enabled: payload.telemetry.enabled ? "1" : "0",
    connection_enabled: payload.connection.enabled ? "1" : "0",
    metadata_enabled: payload.metadata.enabled ? "1" : "0",
    telemetry_interval_sec: String(payload.telemetry.intervalSec),
    connection_interval_sec: String(payload.connection.intervalSec),
    metadata_interval_sec: String(payload.metadata.intervalSec),
    vibration: payload.telemetry.fields.vibration ? "1" : "0",
    temperature: payload.telemetry.fields.temperature ? "1" : "0",
    ax: payload.telemetry.fields.ax ? "1" : "0",
    ay: payload.telemetry.fields.ay ? "1" : "0",
    az: payload.telemetry.fields.az ? "1" : "0",
    signal: payload.telemetry.fields.signal ? "1" : "0",
    spectrum_x: payload.telemetry.fields.spectrumX ? "1" : "0",
    spectrum_y: payload.telemetry.fields.spectrumY ? "1" : "0",
    spectrum_z: payload.telemetry.fields.spectrumZ ? "1" : "0",
    meta_firmware: payload.metadata.fields.firmware ? "1" : "0",
    meta_sensor: payload.metadata.fields.sensor ? "1" : "0",
    meta_site: payload.metadata.fields.site ? "1" : "0",
    meta_zone: payload.metadata.fields.zone ? "1" : "0",
    meta_uuid: payload.metadata.fields.uuid ? "1" : "0",
    meta_device_id: payload.metadata.fields.deviceId ? "1" : "0",
    metadata_sensor_value: payload.metadata.values.sensorVersion,
    metadata_site_value: payload.metadata.values.site,
    metadata_zone_value: payload.metadata.values.zone,
  });

  if (mockMode) {
    if (status) {
      status.className = "status-line success";
      status.textContent = "Mock mode: đã giả lập lưu Data packages.";
    }
    if (submitButton) {
      submitButton.disabled = false;
      submitButton.classList.remove("loading");
    }
    setTimeout(() => setDataPackagesModalVisible(false), 350);
    return;
  }

  try {
    const response = await fetch("/api/data-packages", {
      method: "POST",
      headers: { "Content-Type": "application/x-www-form-urlencoded" },
      body,
    });
    const data = await response.json();
    if (!response.ok || !data.ok) {
      if (status) {
        status.className = "status-line error";
        status.textContent = `Lỗi: ${data.error || response.status}`;
      }
      return;
    }
    if (status) {
      status.className = "status-line success";
      status.textContent = "Đã lưu Data packages.";
    }
    setTimeout(() => setDataPackagesModalVisible(false), 350);
  } catch (error) {
    console.error(error);
    if (status) {
      status.className = "status-line error";
      status.textContent = "Không lưu được Data packages.";
    }
  } finally {
    if (submitButton) {
      submitButton.disabled = false;
      submitButton.classList.remove("loading");
    }
  }
}

function createMockFrame() {
  mockState.frameCounter += 1;
  const sampleRateHz = 3200;
  const sampleCount = 256;
  const lsbPerG = 256;
  const xRaw = [];
  const yRaw = [];
  const zRaw = [];
  const freqX = 23.5;
  const freqY = 37.0;
  const freqZ = 12.0;

  for (let i = 0; i < sampleCount; i += 1) {
    const t = i / sampleRateHz;
    const xG = 0.13 * Math.sin(2 * Math.PI * freqX * t) + randomNoise(0.012);
    const yG = 0.09 * Math.sin(2 * Math.PI * freqY * t + 0.35) + randomNoise(0.012);
    const zG = 1.0 + 0.08 * Math.sin(2 * Math.PI * freqZ * t + 0.7) + randomNoise(0.01);
    xRaw.push(Math.round(xG * lsbPerG));
    yRaw.push(Math.round(yG * lsbPerG));
    zRaw.push(Math.round(zG * lsbPerG));
  }

  const latestIndex = Math.max(xRaw.length - 1, 0);
  const ax = (Number(xRaw[latestIndex] || 0) / lsbPerG) * GRAVITY_MPS2;
  const ay = (Number(yRaw[latestIndex] || 0) / lsbPerG) * GRAVITY_MPS2;
  const az = (Number(zRaw[latestIndex] || 0) / lsbPerG) * GRAVITY_MPS2;
  const temperature = mockState.tempC + randomNoise(0.08);

  return {
    available: true,
    sample_rate_hz: sampleRateHz,
    lsb_per_g: lsbPerG,
    sample_count: sampleCount,
    ax,
    ay,
    az,
    temperature,
    x_raw: xRaw,
    y_raw: yRaw,
    z_raw: zRaw,
  };
}

function getCanvasContext(canvasId, minHeight = 170, fixedHeight = 0) {
  const canvas = document.getElementById(canvasId);
  if (!canvas) {
    return null;
  }
  const ctx = canvas.getContext("2d");
  if (!ctx) {
    return null;
  }

  const dpr = Math.max(window.devicePixelRatio || 1, 1);
  const rect = canvas.getBoundingClientRect();
  const attrWidth = Number(canvas.getAttribute("width")) || 960;
  const attrHeight = Number(canvas.getAttribute("height")) || 240;
  const cssWidth = Math.max(Math.floor(rect.width || attrWidth), 260);
  const ratioHeight = Math.floor((cssWidth * attrHeight) / attrWidth);
  const cssHeight = fixedHeight > 0
    ? Math.max(1, Math.floor(fixedHeight))
    : Math.max(ratioHeight, minHeight);

  canvas.style.height = `${cssHeight}px`;
  canvas.width = Math.max(1, Math.round(cssWidth * dpr));
  canvas.height = Math.max(1, Math.round(cssHeight * dpr));
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);

  return { canvas, ctx, width: cssWidth, height: cssHeight };
}

function formatBytes(bytes) {
  const value = Number(bytes || 0);
  if (value < 1024) {
    return `${value} B`;
  }
  if (value < 1024 * 1024) {
    return `${(value / 1024).toFixed(1)} KB`;
  }
  return `${(value / (1024 * 1024)).toFixed(2)} MB`;
}

function clampPercent(value) {
  if (!Number.isFinite(value)) {
    return 0;
  }
  return Math.min(100, Math.max(0, Math.round(value)));
}

function normalizeOtaStatusData(data) {
  const inProgress = Boolean(data?.ota_in_progress ?? data?.in_progress);
  const hasResult = Boolean(data?.ota_has_result ?? data?.has_result);
  const lastSuccess = Boolean(data?.ota_last_success ?? data?.last_success);
  const rebootPending = Boolean(data?.ota_reboot_pending ?? data?.reboot_pending);
  const bytesReceived = Number(data?.ota_bytes_received ?? data?.bytes_received ?? 0);
  const totalBytes = Number(data?.ota_total_bytes ?? data?.total_bytes ?? 0);
  const error = String(data?.ota_error ?? data?.error ?? "").trim();
  const startMs = Number(data?.ota_start_ms ?? data?.start_ms ?? 0);
  const endMs = Number(data?.ota_end_ms ?? data?.end_ms ?? 0);
  const rebootAtMs = Number(data?.ota_reboot_at_ms ?? data?.reboot_at_ms ?? 0);

  let progressPct = 0;
  if (totalBytes > 0) {
    progressPct = clampPercent((bytesReceived / totalBytes) * 100);
  }
  if (rebootPending || (hasResult && lastSuccess)) {
    progressPct = 100;
  }
  if (inProgress && otaUploadInFlight && otaUploadProgressPct > progressPct) {
    progressPct = otaUploadProgressPct;
  }

  return {
    inProgress,
    hasResult,
    lastSuccess,
    rebootPending,
    bytesReceived: Math.max(0, bytesReceived),
    totalBytes: Math.max(0, totalBytes),
    error,
    startMs: Number.isFinite(startMs) ? startMs : 0,
    endMs: Number.isFinite(endMs) ? endMs : 0,
    rebootAtMs: Number.isFinite(rebootAtMs) ? rebootAtMs : 0,
    progressPct,
  };
}

function setOtaControlsDisabled(disabled) {
  const fileInput = document.getElementById("otaFirmwareFile");
  const uploadButton = document.getElementById("otaUploadBtn");
  if (fileInput) {
    fileInput.disabled = disabled;
  }
  if (uploadButton) {
    uploadButton.disabled = disabled;
    uploadButton.classList.toggle("loading", disabled);
  }
}

function renderOtaStatusFromData(rawData, options = {}) {
  const status = normalizeOtaStatusData(rawData);
  const progressFill = document.getElementById("otaProgressFill");
  const progressBar = document.querySelector(".ota-progress");
  if (progressFill) {
    progressFill.style.width = `${status.progressPct}%`;
  }
  if (progressBar) {
    progressBar.setAttribute("aria-valuenow", String(status.progressPct));
  }

  const bytesText = status.totalBytes > 0
    ? `${formatBytes(status.bytesReceived)} / ${formatBytes(status.totalBytes)}`
    : `${formatBytes(status.bytesReceived)} / -`;
  setText("otaBytesText", bytesText);

  if (!options.keepStatusLine) {
    if (status.inProgress) {
      setStatusLine(
        "otaStatus",
        `Đang upload firmware: ${bytesText}.`,
        ""
      );
    } else if (status.rebootPending) {
      setStatusLine("otaStatus", "Firmware đã ghi xong. Thiết bị sẽ tự reboot trong vài giây.", "success");
    } else if (status.hasResult && status.lastSuccess) {
      setStatusLine("otaStatus", "Cập nhật OTA thành công.", "success");
    } else if (status.hasResult && !status.lastSuccess) {
      setStatusLine("otaStatus", status.error ? `OTA lỗi: ${status.error}` : "OTA lỗi.", "error");
    }
  }

  setOtaControlsDisabled(status.inProgress || otaUploadInFlight);
}

async function refreshOtaStatus() {
  if (mockMode) {
    setStatusLine("otaStatus", "Mock mode: không gọi /api/ota/status.", "");
    return;
  }
  try {
    const response = await fetch("/api/ota/status", { cache: "no-store" });
    const data = await response.json();
    renderOtaStatusFromData(data);
  } catch (error) {
    console.error(error);
    setStatusLine("otaStatus", "Không đọc được trạng thái OTA.", "error");
  }
}

async function uploadOtaFirmware(event) {
  event.preventDefault();
  const fileInput = document.getElementById("otaFirmwareFile");
  const file = fileInput?.files?.[0];
  if (!file) {
    setStatusLine("otaStatus", "Vui lòng chọn file firmware .bin.", "error");
    return;
  }
  if (!String(file.name || "").toLowerCase().endsWith(".bin")) {
    setStatusLine("otaStatus", "File không đúng định dạng .bin.", "error");
    return;
  }
  if (otaUploadInFlight) {
    setStatusLine("otaStatus", "OTA đang chạy, vui lòng chờ hoàn tất.", "");
    return;
  }

  if (mockMode) {
    otaUploadProgressPct = 100;
    renderOtaStatusFromData({
      ota_in_progress: false,
      ota_has_result: true,
      ota_last_success: true,
      ota_reboot_pending: false,
      ota_bytes_received: file.size || 0,
      ota_total_bytes: file.size || 0,
      ota_error: "",
    });
    setStatusLine("otaStatus", "Mock mode: giả lập upload OTA thành công.", "success");
    return;
  }

  otaUploadInFlight = true;
  otaUploadProgressPct = 0;
  setOtaControlsDisabled(true);
  setStatusLine("otaStatus", `Đang upload ${file.name}...`, "");

  const formData = new FormData();
  formData.append("firmware", file, file.name);

  await new Promise((resolve) => {
    const xhr = new XMLHttpRequest();
    xhr.open("POST", "/api/ota/upload", true);

    xhr.upload.onprogress = (progressEvent) => {
      if (!progressEvent.lengthComputable || progressEvent.total <= 0) {
        return;
      }
      otaUploadProgressPct = clampPercent((progressEvent.loaded / progressEvent.total) * 100);
      renderOtaStatusFromData({
        ota_in_progress: true,
        ota_has_result: false,
        ota_last_success: false,
        ota_reboot_pending: false,
        ota_bytes_received: progressEvent.loaded,
        ota_total_bytes: progressEvent.total,
        ota_error: "",
      }, { keepStatusLine: true });
    };

    xhr.onerror = () => {
      setStatusLine("otaStatus", "Upload OTA thất bại do lỗi mạng.", "error");
      resolve();
    };

    xhr.onload = () => {
      let responseData = {};
      try {
        responseData = JSON.parse(xhr.responseText || "{}");
      } catch (parseError) {
        responseData = {};
      }
      if (xhr.status >= 200 && xhr.status < 300) {
        const rebootPending = Boolean(responseData.reboot_pending);
        renderOtaStatusFromData({
          ota_in_progress: false,
          ota_has_result: true,
          ota_last_success: true,
          ota_reboot_pending: rebootPending,
          ota_bytes_received: file.size || 0,
          ota_total_bytes: file.size || 0,
          ota_error: "",
        }, { keepStatusLine: true });
        setStatusLine(
          "otaStatus",
          rebootPending
            ? "Upload OTA thành công. Thiết bị sẽ reboot tự động."
            : "Upload OTA thành công.",
          "success",
        );
      } else {
        const errorText = String(responseData.error || xhr.status || "unknown");
        renderOtaStatusFromData({
          ota_in_progress: false,
          ota_has_result: true,
          ota_last_success: false,
          ota_reboot_pending: false,
          ota_bytes_received: 0,
          ota_total_bytes: file.size || 0,
          ota_error: errorText,
        }, { keepStatusLine: true });
        setStatusLine("otaStatus", `OTA lỗi: ${errorText}`, "error");
      }
      resolve();
    };

    xhr.send(formData);
  });

  otaUploadInFlight = false;
  setOtaControlsDisabled(false);
  await refreshOtaStatus();
}

function setText(id, value) {
  const el = document.getElementById(id);
  if (el) {
    el.textContent = value;
  }
}

function setBadge(id, ok, okText, badText) {
  const el = document.getElementById(id);
  if (!el) {
    return;
  }
  el.textContent = ok ? okText : badText;
  el.className = ok ? "badge ok" : "badge bad";
}

function setLiveState(ok, text) {
  const dot = document.getElementById("liveDot");
  if (dot) {
    dot.classList.toggle("error", !ok);
  }
  setText("liveText", text);
  if (window.Alpine?.store) {
    const store = window.Alpine.store("dashboard");
    if (store) {
      store.liveText = text;
      store.mode = mockMode ? "mock" : "device";
    }
  }
}

function updateWifiSignalBars(rssiDbm, connected) {
  const iconRoot = document.getElementById("wifiSignalBars");
  if (!iconRoot) {
    return;
  }
  const parts = Array.from(iconRoot.querySelectorAll(".wifi-part"));
  let activeCount = 0;

  if (connected && Number.isFinite(rssiDbm)) {
    if (rssiDbm >= -55) activeCount = 4;
    else if (rssiDbm >= -67) activeCount = 3;
    else if (rssiDbm >= -75) activeCount = 2;
    else if (rssiDbm >= -85) activeCount = 1;
    else activeCount = 0;
  }

  parts.forEach((part) => {
    const level = Number(part.getAttribute("data-level") || 0);
    part.classList.toggle("active", level > 0 && level <= activeCount);
  });
}

function setStatusLine(id, text, kind = "") {
  const el = document.getElementById(id);
  if (!el) {
    return;
  }
  el.className = "status-line";
  if (kind) {
    el.classList.add(kind);
  }
  el.textContent = text;
}

function pushHistoryPoint(target, point, limit) {
  target.push(point);
  while (target.length > limit) {
    target.shift();
  }
}

function computeRms(samples) {
  if (!Array.isArray(samples) || !samples.length) {
    return 0;
  }
  let sumSquares = 0;
  let count = 0;
  for (const sample of samples) {
    const value = Number(sample);
    if (!Number.isFinite(value)) {
      continue;
    }
    sumSquares += value * value;
    count += 1;
  }
  if (!count) {
    return 0;
  }
  return Math.sqrt(sumSquares / count);
}

function getAccelTrendLabel() {
  return "RMS";
}

function syncAccelTrendModeButtons() {
  const buttons = document.querySelectorAll("[data-trend-mode]");
  buttons.forEach((button) => {
    const isActive = button.dataset.trendMode === accelTrendMode;
    button.classList.toggle("active", isActive);
    button.setAttribute("aria-pressed", isActive ? "true" : "false");
  });
}

function renderAccelTrend() {
  if (!accelHistory.length) {
    setText("waveRange", "Capture time: -");
    setText("displacementRange", "Capture time: -");
    setText("waveStats", `${getAccelTrendLabel()}: X - | Y - | Z -`);
    return;
  }

  const getAxisValue = (point, axis) => point[`rms${axis}`];
  const accelSeriesX = accelHistory.map((point) => ({ x: point.x, y: getAxisValue(point, "Ax") }));
  const accelSeriesY = accelHistory.map((point) => ({ x: point.x, y: getAxisValue(point, "Ay") }));
  const accelSeriesZ = accelHistory.map((point) => ({ x: point.x, y: getAxisValue(point, "Az") }));
  const allValues = accelSeriesX
    .concat(accelSeriesY, accelSeriesZ)
    .map((point) => Number(point.y))
    .filter((value) => Number.isFinite(value));
  const yMin = 0;
  const yMax = Math.max(accelRmsMinYAxisMps2, ...(allValues.map((value) => value * 1.15)));

  drawLineChart("accelChart", [
    { name: "X", points: accelSeriesX, color: "#58d1ff" },
    { name: "Y", points: accelSeriesY, color: "#7ae582" },
    { name: "Z", points: accelSeriesZ, color: "#ffbf69" },
  ], {
    yMin,
    yMax,
    xMin: accelSeriesX[0].x,
    xMax: accelSeriesX[accelSeriesX.length - 1].x,
    xLabelLeft: `${Math.round(accelSeriesX[0].x)} ms`,
    xLabelRight: `${Math.round(accelSeriesX[accelSeriesX.length - 1].x)} ms`,
    yLabelTop: `${yMax.toFixed(2)} m/s²`,
    yLabelBottom: `${yMin.toFixed(2)} m/s²`,
    unit: "m/s²",
    valueDecimals: 3,
  });

  const latestPoint = accelHistory[accelHistory.length - 1];
  setText("waveRange", `Capture time: ${Math.round(accelSeriesX[0].x)} -> ${Math.round(accelSeriesX[accelSeriesX.length - 1].x)} ms`);
  setText(
    "waveStats",
    `${getAccelTrendLabel()}: X ${getAxisValue(latestPoint, "Ax").toFixed(2)} | Y ${getAxisValue(latestPoint, "Ay").toFixed(2)} | Z ${getAxisValue(latestPoint, "Az").toFixed(2)} m/s²`,
  );
}

function renderVelocityTrend() {
  if (!velocityHistory.length) {
    setText("velocityRange", "Capture time: -");
    setText("velocityStats", "VRMS: X - | Y - | Z -");
    drawEmptyState("velocityChart", "Waiting for velocity RMS");
    return;
  }

  const vx = velocityHistory.map((point) => ({ x: point.x, y: point.vx }));
  const vy = velocityHistory.map((point) => ({ x: point.x, y: point.vy }));
  const vz = velocityHistory.map((point) => ({ x: point.x, y: point.vz }));
  const allValues = vx.concat(vy, vz).map((point) => Math.abs(point.y)).filter(Number.isFinite);
  const yMax = Math.max(velocityRmsMinYAxisMms, ...(allValues.map((value) => value * 1.15)));

  drawLineChart("velocityChart", [
    { name: "X", points: vx, color: "#58d1ff" },
    { name: "Y", points: vy, color: "#7ae582" },
    { name: "Z", points: vz, color: "#ffbf69" },
  ], {
    xLabelLeft: vx.length ? `${Math.round(vx[0].x)} ms` : "0 ms",
    xLabelRight: vx.length ? `${Math.round(vx[vx.length - 1].x)} ms` : "0 ms",
    yLabelTop: `${yMax.toFixed(yMax < 10 ? 2 : 1)} mm/s`,
    yLabelBottom: "0 mm/s",
    yMin: 0,
    yMax,
    unit: "mm/s",
    valueDecimals: yMax < 10 ? 3 : 2,
    minHeight: 170,
  });

  const latest = velocityHistory[velocityHistory.length - 1];
  setText("velocityRange", `Capture time: ${Math.round(vx[0].x)} -> ${Math.round(vx[vx.length - 1].x)} ms`);
  setText("velocityStats", `VRMS: X ${latest.vx.toFixed(3)} | Y ${latest.vy.toFixed(3)} | Z ${latest.vz.toFixed(3)} mm/s RMS`);
}

function renderDisplacementTrend() {
  if (!displacementHistory.length) {
    setText("displacementRange", "Capture time: -");
    setText("displacementStats", "DRMS: X - | Y - | Z -");
    return;
  }

  const dx = displacementHistory.map((point) => ({ x: point.x, y: point.dx }));
  const dy = displacementHistory.map((point) => ({ x: point.x, y: point.dy }));
  const dz = displacementHistory.map((point) => ({ x: point.x, y: point.dz }));
  const allValues = dx.concat(dy, dz).map((point) => Math.abs(point.y)).filter(Number.isFinite);
  const yMax = Math.max(displacementRmsMinYAxisUm, ...(allValues.map((value) => value * 1.15)));

  drawLineChart("displacementChart", [
    { name: "X", points: dx, color: "#58d1ff" },
    { name: "Y", points: dy, color: "#7ae582" },
    { name: "Z", points: dz, color: "#ffbf69" },
  ], {
    xLabelLeft: dx.length ? `${Math.round(dx[0].x)} ms` : "0 ms",
    xLabelRight: dx.length ? `${Math.round(dx[dx.length - 1].x)} ms` : "0 ms",
    yLabelTop: `${yMax.toFixed(yMax < 10 ? 2 : 1)} µm`,
    yLabelBottom: "0 µm",
    yMin: 0,
    yMax,
    unit: "µm",
    valueDecimals: yMax < 10 ? 2 : 1,
    minHeight: 170,
  });

  const latest = displacementHistory[displacementHistory.length - 1];
  setText("displacementRange", `Capture time: ${Math.round(dx[0].x)} -> ${Math.round(dx[dx.length - 1].x)} ms`);
  setText("displacementStats", `DRMS: X ${formatDisplacementRms(latest.dx)} | Y ${formatDisplacementRms(latest.dy)} | Z ${formatDisplacementRms(latest.dz)}`);
}

function setAccelTrendMode(mode) {
  if (!Object.values(accelTrendModes).includes(mode) || accelTrendMode === mode) {
    syncAccelTrendModeButtons();
    return;
  }
  accelTrendMode = mode;
  syncAccelTrendModeButtons();
  renderAccelTrend();
}

function drawEmptyState(canvasId, message, options = {}) {
  const view = getCanvasContext(
    canvasId,
    options.minHeight || 170,
    options.fixedHeight || 0,
  );
  if (!view) {
    return;
  }
  const { ctx, width, height } = view;
  ctx.clearRect(0, 0, width, height);
  ctx.fillStyle = "#0a111d";
  ctx.fillRect(0, 0, width, height);
  ctx.fillStyle = "#9fb0cd";
  ctx.font = `500 12px ${chartFont}`;
  ctx.textAlign = "center";
  ctx.fillText(message, width / 2, height / 2);
}

function drawLineChart(canvasId, seriesList, options = {}) {
  const view = getCanvasContext(
    canvasId,
    options.minHeight || 170,
    options.fixedHeight || 0,
  );
  if (!view) {
    return;
  }
  const { ctx, width, height } = view;

  const dense = width < 520;
  const padLeft = dense ? 42 : 54;
  const padRight = dense ? 10 : 16;
  const padTop = dense ? 14 : 16;
  const padBottom = dense ? 24 : 28;
  const innerWidth = width - padLeft - padRight;
  const innerHeight = height - padTop - padBottom;
  const allPoints = seriesList.flatMap((series) => series.points || []);

  ctx.clearRect(0, 0, width, height);
  ctx.fillStyle = "#0a111d";
  ctx.fillRect(0, 0, width, height);

  if (!allPoints.length) {
    drawEmptyState(canvasId, "No data");
    return;
  }

  let xMin = Number.isFinite(options.xMin) ? options.xMin : Math.min(...allPoints.map((point) => point.x));
  let xMax = Number.isFinite(options.xMax) ? options.xMax : Math.max(...allPoints.map((point) => point.x));
  let yMin = Number.isFinite(options.yMin) ? options.yMin : Math.min(...allPoints.map((point) => point.y));
  let yMax = Number.isFinite(options.yMax) ? options.yMax : Math.max(...allPoints.map((point) => point.y));

  if (xMin === xMax) {
    xMax = xMin + 1;
  }
  if (yMin === yMax) {
    yMin -= 1;
    yMax += 1;
  }

  const xRange = xMax - xMin;
  const yRange = yMax - yMin;
  const xToCanvas = (value) => padLeft + ((value - xMin) / xRange) * innerWidth;
  const yToCanvas = (value) => padTop + innerHeight - ((value - yMin) / yRange) * innerHeight;

  const xTicks = dense ? 3 : 4;
  const yTicks = dense ? 4 : 5;
  ctx.strokeStyle = "rgba(159, 176, 205, 0.12)";
  ctx.lineWidth = 1;
  for (let i = 0; i <= yTicks; i += 1) {
    const y = padTop + (innerHeight * i) / yTicks;
    ctx.beginPath();
    ctx.moveTo(padLeft, y);
    ctx.lineTo(width - padRight, y);
    ctx.stroke();
  }
  for (let i = 0; i <= xTicks; i += 1) {
    const x = padLeft + (innerWidth * i) / xTicks;
    ctx.beginPath();
    ctx.moveTo(x, padTop);
    ctx.lineTo(x, height - padBottom);
    ctx.stroke();
  }

  ctx.fillStyle = "#8fa3c6";
  ctx.font = `500 ${dense ? 10 : 11}px ${chartFont}`;
  ctx.textAlign = "left";
  ctx.fillText(options.yLabelTop || `${yMax.toFixed(2)}`, 6, padTop + 3);
  ctx.fillText(options.yLabelBottom || `${yMin.toFixed(2)}`, 6, padTop + innerHeight);
  ctx.fillText(options.xLabelLeft || `${Math.round(xMin)}`, padLeft, height - 8);
  ctx.textAlign = "right";
  ctx.fillText(options.xLabelRight || `${Math.round(xMax)}`, width - padRight, height - 8);

  const endLabels = [];
  const unit = options.unit || "g";
  const valueDecimals = Number.isFinite(options.valueDecimals) ? options.valueDecimals : 3;

  seriesList.forEach((series) => {
    const points = series.points || [];
    if (points.length < 2) {
      return;
    }
    ctx.beginPath();
    ctx.strokeStyle = series.color;
    ctx.lineWidth = series.lineWidth || 1.8;
    points.forEach((point, index) => {
      const x = xToCanvas(point.x);
      const y = yToCanvas(point.y);
      if (index === 0) {
        ctx.moveTo(x, y);
      } else {
        ctx.lineTo(x, y);
      }
    });
    ctx.stroke();

    const lastPoint = points[points.length - 1];
    if (!lastPoint) {
      return;
    }

    const markerX = xToCanvas(lastPoint.x);
    const markerY = yToCanvas(lastPoint.y);
    ctx.fillStyle = series.color;
    ctx.beginPath();
    ctx.arc(markerX, markerY, dense ? 2.2 : 2.8, 0, Math.PI * 2);
    ctx.fill();

    if (!options.hideEndLabels) {
      endLabels.push({
        label: series.name || "-",
        value: `${lastPoint.y.toFixed(valueDecimals)} ${unit}`,
        color: series.color,
        anchorX: markerX,
        anchorY: markerY,
      });
    }

    if (options.showPeakLabels) {
      const peakPoint = points.reduce((best, item) => (item.y > best.y ? item : best), points[0]);
      if (peakPoint) {
        const peakX = xToCanvas(peakPoint.x);
        const peakY = yToCanvas(peakPoint.y);
        const peakLabel = `Peak ${peakPoint.y.toFixed(valueDecimals)} ${unit}`;
        ctx.font = `500 ${dense ? 9 : 10}px ${chartFont}`;
        const labelW = ctx.measureText(peakLabel).width + 8;
        const labelH = dense ? 14 : 16;
        const boxX = Math.max(
          padLeft,
          Math.min(peakX - labelW / 2, width - padRight - labelW),
        );
        const boxY = Math.max(padTop + 2, peakY - labelH - 6);

        ctx.fillStyle = "rgba(6, 14, 28, 0.9)";
        ctx.fillRect(boxX, boxY, labelW, labelH);
        ctx.strokeStyle = "rgba(159, 176, 205, 0.25)";
        ctx.strokeRect(boxX, boxY, labelW, labelH);
        ctx.fillStyle = series.color;
        ctx.fillRect(boxX + 3, boxY + 3, 3, labelH - 6);
        ctx.fillStyle = "#edf4ff";
        ctx.textAlign = "left";
        ctx.fillText(peakLabel, boxX + 8, boxY + labelH - 4);
      }
    }
  });

  if (endLabels.length) {
    const minGap = dense ? 13 : 16;
    const labelX = width - padRight - 6;

    endLabels.sort((a, b) => a.anchorY - b.anchorY);
    for (let i = 1; i < endLabels.length; i += 1) {
      endLabels[i].anchorY = Math.max(endLabels[i].anchorY, endLabels[i - 1].anchorY + minGap);
    }
    for (let i = endLabels.length - 2; i >= 0; i -= 1) {
      endLabels[i].anchorY = Math.min(endLabels[i].anchorY, endLabels[i + 1].anchorY - minGap);
    }
    endLabels.forEach((item) => {
      item.anchorY = Math.max(padTop + 10, Math.min(item.anchorY, height - padBottom - 10));
    });

    endLabels.forEach((item) => {
      const text = `${item.label}: ${item.value}`;
      ctx.font = `500 ${dense ? 9 : 10}px ${chartFont}`;
      const textWidth = Math.ceil(ctx.measureText(text).width);
      const boxW = textWidth + 12;
      const boxH = dense ? 14 : 16;
      const boxX = labelX - boxW;
      const boxY = Math.round(item.anchorY - boxH / 2);

      ctx.strokeStyle = item.color;
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.moveTo(item.anchorX + 4, item.anchorY);
      ctx.lineTo(boxX - 3, item.anchorY);
      ctx.stroke();

      ctx.fillStyle = "rgba(8, 16, 29, 0.88)";
      ctx.fillRect(boxX, boxY, boxW, boxH);
      ctx.strokeStyle = "rgba(159, 176, 205, 0.18)";
      ctx.strokeRect(boxX, boxY, boxW, boxH);
      ctx.fillStyle = item.color;
      ctx.fillRect(boxX + 4, boxY + 3, 4, boxH - 6);
      ctx.textAlign = "left";
      ctx.fillStyle = "#edf4ff";
      ctx.fillText(text, boxX + 11, boxY + boxH - 4);
    });
  }
}

function drawBarChart(canvasId, bars, options = {}) {
  const view = getCanvasContext(canvasId, options.minHeight || 170);
  if (!view) {
    return;
  }
  const { ctx, width, height } = view;

  const dense = width < 460;
  const padLeft = dense ? 42 : 54;
  const padRight = dense ? 10 : 16;
  const padTop = dense ? 14 : 16;
  const padBottom = dense ? 24 : 28;
  const innerWidth = width - padLeft - padRight;
  const innerHeight = height - padTop - padBottom;

  ctx.clearRect(0, 0, width, height);
  ctx.fillStyle = "#0a111d";
  ctx.fillRect(0, 0, width, height);

  if (!bars.length) {
    drawEmptyState(canvasId, "No data");
    return;
  }

  const xMax = Number.isFinite(options.xMax) ? options.xMax : Math.max(...bars.map((bar) => bar.x));
  const yMax = Number.isFinite(options.yMax) ? options.yMax : Math.max(...bars.map((bar) => bar.y), 0.01);
  const barWidth = innerWidth / Math.max(bars.length, 1);

  ctx.strokeStyle = "rgba(159, 176, 205, 0.12)";
  ctx.lineWidth = 1;
  const yTicks = dense ? 3 : 4;
  for (let i = 0; i <= yTicks; i += 1) {
    const y = padTop + (innerHeight * i) / yTicks;
    ctx.beginPath();
    ctx.moveTo(padLeft, y);
    ctx.lineTo(width - padRight, y);
    ctx.stroke();
  }

  ctx.fillStyle = "#8fa3c6";
  ctx.font = `500 ${dense ? 10 : 11}px ${chartFont}`;
  ctx.textAlign = "left";
  ctx.fillText(options.yLabelTop || `${yMax.toFixed(2)}`, 6, padTop + 3);
  ctx.fillText(options.yLabelBottom || "0", 8, padTop + innerHeight);
  ctx.fillText(options.xLabelLeft || "0 Hz", padLeft, height - 8);
  ctx.textAlign = "right";
  ctx.fillText(options.xLabelRight || `${Math.round(xMax)} Hz`, width - padRight, height - 8);

  ctx.fillStyle = options.color || "#58d1ff";
  let peakBar = null;
  bars.forEach((bar, index) => {
    const normalized = Math.max(bar.y, 0) / Math.max(yMax, 0.0001);
    const rawBarHeight = normalized * innerHeight;
    const barHeight = bar.y > 0 ? Math.max(rawBarHeight, 1.5) : 0;
    const x = padLeft + index * barWidth + 1;
    const y = padTop + innerHeight - barHeight;
    ctx.fillRect(x, y, Math.max(barWidth - 2, 1), barHeight);
    if (!peakBar || bar.y > peakBar.y) {
      peakBar = {
        xCenter: x + Math.max(barWidth - 2, 1) / 2,
        yTop: y,
        freq: bar.x,
        amp: bar.y,
      };
    }
  });

  const peakFreq = Number.isFinite(options.peakFreq) ? options.peakFreq : peakBar?.freq;
  const peakAmp = Number.isFinite(options.peakAmp) ? options.peakAmp : peakBar?.amp;
  const unit = options.unit || "g";
  const showPeakOverlay = options.showPeakOverlay !== false;

  if (showPeakOverlay && peakBar && peakAmp > 0) {
    const peakX = padLeft + (peakFreq / Math.max(xMax, 0.0001)) * innerWidth;
    ctx.strokeStyle = "rgba(255, 255, 255, 0.2)";
    ctx.setLineDash([3, 3]);
    ctx.beginPath();
    ctx.moveTo(peakX, padTop);
    ctx.lineTo(peakX, padTop + innerHeight);
    ctx.stroke();
    ctx.setLineDash([]);

    const label = `Peak ${peakFreq.toFixed(1)} Hz | ${peakAmp.toFixed(3)} ${unit}`;
    ctx.font = `500 ${dense ? 9 : 10}px ${chartFont}`;
    const textW = Math.ceil(ctx.measureText(label).width);
    const boxW = textW + 12;
    const boxH = dense ? 16 : 18;
    const boxX = Math.max(padLeft, width - padRight - boxW);
    const boxY = padTop + 6;

    ctx.fillStyle = "rgba(8, 16, 29, 0.9)";
    ctx.fillRect(boxX, boxY, boxW, boxH);
    ctx.strokeStyle = "rgba(159, 176, 205, 0.2)";
    ctx.strokeRect(boxX, boxY, boxW, boxH);
    ctx.fillStyle = "#edf3ff";
    ctx.textAlign = "left";
    ctx.fillText(label, boxX + 6, boxY + boxH - 5);
  }
}

function radix2FftReal(samples, fs) {
  const n = samples.length;
  if (n < 8 || (n & (n - 1)) !== 0 || fs <= 0) {
    return [];
  }

  const re = new Float64Array(n);
  const im = new Float64Array(n);
  let mean = 0;
  for (let i = 0; i < n; i += 1) {
    mean += samples[i];
  }
  mean /= n;

  let windowSum = 0;
  for (let i = 0; i < n; i += 1) {
    const win = 0.5 - 0.5 * Math.cos((2 * Math.PI * i) / (n - 1));
    re[i] = (samples[i] - mean) * win;
    windowSum += win;
  }

  let j = 0;
  for (let i = 1; i < n; i += 1) {
    let bit = n >> 1;
    while (j & bit) {
      j ^= bit;
      bit >>= 1;
    }
    j ^= bit;
    if (i < j) {
      const tr = re[i];
      const ti = im[i];
      re[i] = re[j];
      im[i] = im[j];
      re[j] = tr;
      im[j] = ti;
    }
  }

  for (let len = 2; len <= n; len <<= 1) {
    const angle = (-2 * Math.PI) / len;
    const half = len >> 1;
    for (let start = 0; start < n; start += len) {
      for (let k = 0; k < half; k += 1) {
        const evenIndex = start + k;
        const oddIndex = evenIndex + half;
        const cos = Math.cos(angle * k);
        const sin = Math.sin(angle * k);
        const tre = re[oddIndex] * cos - im[oddIndex] * sin;
        const tim = re[oddIndex] * sin + im[oddIndex] * cos;

        re[oddIndex] = re[evenIndex] - tre;
        im[oddIndex] = im[evenIndex] - tim;
        re[evenIndex] += tre;
        im[evenIndex] += tim;
      }
    }
  }

  const scale = 2 / Math.max(windowSum, 1);
  const spectrum = [];
  for (let i = 1; i <= n / 2; i += 1) {
    spectrum.push({
      x: (i * fs) / n,
      y: Math.hypot(re[i], im[i]) * scale * Math.SQRT1_2,
    });
  }
  return spectrum;
}

function dominantPeak(points) {
  if (!points.length) {
    return null;
  }
  return points.reduce((best, point) => (point.y > best.y ? point : best), points[0]);
}

function computeAutoFftYMax(...seriesList) {
  let maxY = 0;
  seriesList.forEach((points) => {
    (points || []).forEach((point) => {
      const y = Number(point?.y);
      if (Number.isFinite(y) && y > maxY) {
        maxY = y;
      }
    });
  });
  if (maxY <= 0) {
    return fftRmsYAxisMinAutoMaxMps2;
  }
  const padded = maxY * 1.25;
  const floor = Math.max(fftRmsYAxisMinAutoMaxMps2, padded);
  if (floor <= 1) {
    return Math.ceil(floor * 20) / 20;
  }
  if (floor <= 10) {
    return Math.ceil(floor * 10) / 10;
  }
  return Math.min(fftRmsYAxisDefaultMaxMps2, Math.ceil(floor));
}

function computeDisplacementRmsUm(spectrum, minHz = displacementRmsBandMinHz, maxHz = displacementRmsBandMaxHz) {
  let sumSquares = 0;
  (spectrum || []).forEach((point) => {
    const freqHz = Number(point?.x);
    const accelMps2 = Number(point?.y);
    if (!Number.isFinite(freqHz) || !Number.isFinite(accelMps2)) return;
    if (freqHz < minHz || freqHz > maxHz || freqHz <= 0) return;
    const omega = 2 * Math.PI * freqHz;
    const displacementM = accelMps2 / (omega * omega);
    sumSquares += displacementM * displacementM;
  });
  return Math.sqrt(sumSquares) * 1000000;
}

function computeVelocityRmsMms(spectrum, minHz = velocityRmsBandMinHz, maxHz = velocityRmsBandMaxHz) {
  let sumSquares = 0;
  (spectrum || []).forEach((point) => {
    const freqHz = Number(point?.x);
    const accelMps2 = Number(point?.y);
    if (!Number.isFinite(freqHz) || !Number.isFinite(accelMps2)) return;
    if (freqHz < minHz || freqHz > maxHz || freqHz <= 0) return;
    const omega = 2 * Math.PI * freqHz;
    const velocityMps = accelMps2 / omega;
    sumSquares += velocityMps * velocityMps;
  });
  return Math.sqrt(sumSquares) * 1000;
}

function formatDisplacementRms(value) {
  if (!Number.isFinite(value)) return "-";
  return `${value.toFixed(value < 10 ? 2 : 1)} µm`;
}

function renderTerminalLogs(text, force = false) {
  const node = document.getElementById("espTerminal");
  if (!node) {
    return;
  }
  const normalized = String(text || "");
  if (!force && normalized === terminalLogText) {
    return;
  }
  const nearBottom = node.scrollHeight - node.scrollTop - node.clientHeight < 24;
  node.textContent = normalized || "// Waiting for logs...";
  terminalLogText = normalized;
  if (nearBottom || force) {
    node.scrollTop = node.scrollHeight;
  }
}

function clampTerminalLines(text) {
  const normalized = String(text || "").replace(/\r/g, "");
  const lines = normalized.split("\n");
  if (lines.length <= TERMINAL_MAX_LINES) {
    return normalized;
  }
  return lines.slice(lines.length - TERMINAL_MAX_LINES).join("\n");
}

function appendTerminalChunk(chunk, overflow = false, dropped = 0) {
  const piece = String(chunk || "");
  if (overflow) {
    const notice = dropped > 0
      ? `[terminal] missed ${dropped} bytes (buffer overflow)\n`
      : "[terminal] buffer overflow, synchronized to latest logs\n";
    terminalLogText = notice + piece;
  } else {
    terminalLogText += piece;
  }
  terminalLogText = clampTerminalLines(terminalLogText);
  renderTerminalLogs(terminalLogText, overflow);
}

async function refreshTerminalLogs() {
  if (!ENABLE_WEB_TERMINAL) {
    return;
  }
  if (mockMode) {
    return;
  }
  const now = Date.now();
  if (now - lastTerminalFetchMs < TERMINAL_POLL_INTERVAL_MS) {
    return;
  }
  lastTerminalFetchMs = now;
  try {
    for (let i = 0; i < 8; i += 1) {
      const response = await fetch(`/api/logs?since=${terminalCursor}`, { cache: "no-store" });
      const data = await response.json();
      if (!response.ok || !data.ok) {
        return;
      }

      const nextCursor = Number(data.cursor ?? terminalCursor);
      const chunk = String(data.chunk || "");
      const overflow = Boolean(data.overflow);
      const dropped = Number(data.dropped || 0);
      const changed = Boolean(data.changed);
      const hasMore = Boolean(data.more);

      if (changed) {
        appendTerminalChunk(chunk, overflow, dropped);
      }

      if (Number.isFinite(nextCursor) && nextCursor >= 0) {
        terminalCursor = nextCursor;
      }

      if (!hasMore) {
        break;
      }
    }
  } catch (error) {
    console.error(error);
  }
}

async function terminalPollLoop() {
  if (!ENABLE_WEB_TERMINAL) {
    return;
  }
  if (!mockMode) {
    await refreshTerminalLogs();
  }
  terminalPollTimer = setTimeout(terminalPollLoop, TERMINAL_POLL_INTERVAL_MS);
}

function renderSystemStatus(data) {
  if (typeof data.seq === "number" && data.seq < latestStatusSeq) {
    return;
  }
  if (typeof data.seq === "number") {
    latestStatusSeq = data.seq;
  }
  latestStatusSnapshot = data;

  setText("uptime", `${data.uptime_sec ?? "-"} s`);
  setText("mode", data.wifi_mode ?? "-");
  setText("staip", data.sta_ip ?? "-");
  const staRssiDbm = Number(data.sta_rssi_dbm || 0);
  setText("staRssi", data.sta_connected ? `${staRssiDbm} dBm` : "-");
  updateWifiSignalBars(staRssiDbm, Boolean(data.sta_connected));
  setText("staSignalQuality", data.sta_signal_quality || "-");
  setText("apip", data.ap_ip ?? "-");
  setText("targetSsid", data.sta_target_ssid || "-");
  setText("versionSystem", data.version_firmware ?? "-");
  setText("uuid", data.uuid ?? "-");
  const deviceEyebrow = document.getElementById("deviceEyebrow");
  if (deviceEyebrow) {
    const deviceIdLabel = String(data.firmware_name || data.socket_device_id || data.uuid || "ESP8266").trim()
      || "ESP8266";
    deviceEyebrow.textContent = `${deviceIdLabel} / ADXL345`;
  }
  const socketServerIpInput = document.getElementById("socketServerIp");
  const socketServerPortInput = document.getElementById("socketServerPort");
  const socketServerRaw = String(data.socket_server || "").trim();
  const socketParts = socketServerRaw ? splitSocketServer(socketServerRaw) : null;
  if (socketServerIpInput && document.activeElement !== socketServerIpInput) {
    if (socketParts) {
      socketServerIpInput.value = socketParts.ip;
    } else if (!String(socketServerIpInput.value || "").trim()) {
      socketServerIpInput.value = DEFAULT_SOCKET_SERVER_IP;
    }
  }
  if (socketServerPortInput && document.activeElement !== socketServerPortInput) {
    if (socketParts) {
      socketServerPortInput.value = socketParts.port;
    } else if (!String(socketServerPortInput.value || "").trim()) {
      socketServerPortInput.value = DEFAULT_SOCKET_SERVER_PORT;
    }
  }
  if (
    !dataPackagesHydrated
    || !dataPackagesModalOpen
  ) {
    applyDataPackagesConfigToForm(readDataPackagesConfigFromStatus(data), !dataPackagesHydrated);
  }

  setBadge("staBadge", Boolean(data.sta_connected), "Connected", "Disconnected");
  setBadge("sensorBadge", Boolean(data.sensor_online), "Online", "Offline");
  setText("sampleRate", data.frame_fs ? `${Number(data.frame_fs).toFixed(2)} Hz` : "-");
  setText("sampleCount", data.sample_count ?? "-");
  setText("tempState", data.temp_text || "No data");
  const tempC = Number(data.temp_c);
  const uptimeSec = Number(data.uptime_sec);
  if (Number.isFinite(tempC) && Number.isFinite(uptimeSec) && tempC > -100 && tempC < 150) {
    pushHistoryPoint(tempHistory, { x: uptimeSec, y: tempC }, tempHistoryLimit);
  }

  if (tempHistory.length >= 2) {
    const minTemp = Math.min(...tempHistory.map((point) => point.y));
    const maxTemp = Math.max(...tempHistory.map((point) => point.y));
    const lastTemp = tempHistory[tempHistory.length - 1].y;
    const low = Math.floor((minTemp - 0.3) * 10) / 10;
    const high = Math.ceil((maxTemp + 0.3) * 10) / 10;
    drawLineChart("tempChart", [
      { name: "Temp", points: tempHistory, color: "#ff8c69", lineWidth: 2.0 },
    ], {
      minHeight: 150,
      fixedHeight: 150,
      yMin: low,
      yMax: high,
      xMin: tempHistory[0].x,
      xMax: tempHistory[tempHistory.length - 1].x,
      xLabelLeft: `${Math.round(tempHistory[0].x)} s`,
      xLabelRight: `${Math.round(tempHistory[tempHistory.length - 1].x)} s`,
      yLabelTop: `${high.toFixed(1)} °C`,
      yLabelBottom: `${low.toFixed(1)} °C`,
      unit: "°C",
      valueDecimals: 2,
      showPeakLabels: true,
    });
    setText("tempRange", `Window: ${Math.round(tempHistory[0].x)} -> ${Math.round(tempHistory[tempHistory.length - 1].x)} s`);
    setText("tempStats", `Current: ${lastTemp.toFixed(2)} °C | Min: ${minTemp.toFixed(2)} °C | Max: ${maxTemp.toFixed(2)} °C`);
  } else {
    drawEmptyState("tempChart", "Waiting for temperature", { minHeight: 150, fixedHeight: 150 });
    setText("tempRange", "Window: -");
    setText("tempStats", "Current: - | Min: - | Max: -");
  }

  if (data.calibration_in_progress) {
    setStatusLine("captureStatus", "Thiết bị đang cập nhật zero-offset.", "");
  } else if (data.calibration_pending) {
    setStatusLine("captureStatus", "Lệnh offset đang chờ thực thi.", "");
  } else if (data.capture_in_progress) {
    setStatusLine("captureStatus", "Web đã gửi lệnh, thiết bị đang đo.", "");
  } else if (data.capture_pending) {
    setStatusLine("captureStatus", "Web đã xếp hàng lệnh đo tiếp theo.", "");
  } else {
    setStatusLine("captureStatus", data.calibration_done
      ? "Web sẽ tự gửi lệnh capture khi thiết bị idle."
      : "Thiết bị sẽ tự offset khi khởi động.", "");
  }

  const accel = Array.isArray(data.accel_g) ? data.accel_g : [0, 0, 0];
  setText("accelXNow", `${((Number(accel[0]) || 0) * GRAVITY_MPS2).toFixed(2)} m/s²`);
  setText("accelYNow", `${((Number(accel[1]) || 0) * GRAVITY_MPS2).toFixed(2)} m/s²`);
  setText("accelZNow", `${((Number(accel[2]) || 0) * GRAVITY_MPS2).toFixed(2)} m/s²`);

  const heapTotal = Number(data.heap_total || 0);
  const freeHeap = Number(data.free_heap || 0);
  const usedHeap = Math.max(heapTotal - freeHeap, 0);
  const usedHeapPct = heapTotal > 0 ? (usedHeap * 100) / heapTotal : 0;
  const flashTotal = Number(data.flash_total || 0);
  const flashUsed = Number(data.flash_used || 0);
  const flashFree = Number(data.flash_free || 0);
  const flashUsedPct = flashTotal > 0 ? (flashUsed * 100) / flashTotal : 0;

  setText("heapUsedPct", `${usedHeapPct.toFixed(1)}%`);
  setText("heapUsed", formatBytes(usedHeap));
  setText("freeHeap", formatBytes(freeHeap));
  setText("heapTotal", formatBytes(heapTotal));
  setText("largestHeapBlock", formatBytes(Number(data.largest_heap_block || 0)));
  setText("flashUsedPct", `${flashUsedPct.toFixed(1)}%`);
  setText("flashUsed", formatBytes(flashUsed));
  setText("flashFree", formatBytes(flashFree));
  setText("flashTotal", formatBytes(flashTotal));

  const heapFill = document.getElementById("heapUsedFill");
  const flashFill = document.getElementById("flashUsedFill");
  if (heapFill) {
    heapFill.style.width = `${Math.min(Math.max(usedHeapPct, 0), 100)}%`;
  }
  if (flashFill) {
    flashFill.style.width = `${Math.min(Math.max(flashUsedPct, 0), 100)}%`;
  }

  renderOtaStatusFromData(data, { keepStatusLine: false });
}

function renderFrame(frame) {
  if (!frame || !frame.available) {
    drawEmptyState("accelChart", "Waiting for frame");
    drawEmptyState("velocityChart", "Waiting for frame");
    drawEmptyState("displacementChart", "Waiting for frame");
    if (ENABLE_WEB_SPECTRUM) {
      drawEmptyState("fftXChart", "Waiting for frame");
      drawEmptyState("fftYChart", "Waiting for frame");
      drawEmptyState("fftZChart", "Waiting for frame");
    }
    setText("waveRange", "Capture time: -");
    setText("velocityRange", "Capture time: -");
    setText("fftXPeak", "-");
    setText("fftYPeak", "-");
    setText("fftZPeak", "-");
    setText("waveStats", `${getAccelTrendLabel()}: X - | Y - | Z -`);
    setText("velocityStats", "VRMS: X - | Y - | Z -");
    return;
  }

  const fs = Number(frame.sample_rate_hz || 0);
  const lsbPerG = Number(frame.lsb_per_g || 256);
  const xRaw = Array.isArray(frame.x_raw) ? frame.x_raw.map(Number) : [];
  const yRaw = Array.isArray(frame.y_raw) ? frame.y_raw.map(Number) : [];
  const zRaw = Array.isArray(frame.z_raw) ? frame.z_raw.map(Number) : [];

  if (!xRaw.length || !yRaw.length || !zRaw.length || fs <= 0) {
    drawEmptyState("accelChart", "Frame invalid");
    drawEmptyState("velocityChart", "Frame invalid");
    drawEmptyState("displacementChart", "Frame invalid");
    if (ENABLE_WEB_SPECTRUM) {
      drawEmptyState("fftXChart", "Frame invalid");
      drawEmptyState("fftYChart", "Frame invalid");
      drawEmptyState("fftZChart", "Frame invalid");
    }
    setText("fftXPeak", "-");
    setText("fftYPeak", "-");
    setText("fftZPeak", "-");
    setText("waveStats", `${getAccelTrendLabel()}: X - | Y - | Z -`);
    setText("velocityStats", "VRMS: X - | Y - | Z -");
    return;
  }

  const xSamplesMps2 = xRaw.map((value) => (value / lsbPerG) * GRAVITY_MPS2);
  const ySamplesMps2 = yRaw.map((value) => (value / lsbPerG) * GRAVITY_MPS2);
  const zSamplesMps2 = zRaw.map((value) => (value / lsbPerG) * GRAVITY_MPS2);

  const rmsX = computeRms(xSamplesMps2);
  const rmsY = computeRms(ySamplesMps2);
  const rmsZ = computeRms(zSamplesMps2);

  let frameEndMs = Number(frame.frame_end_ms);
  if (!Number.isFinite(frameEndMs) || frameEndMs <= 0) {
    const frameDurationMs = (xRaw.length / fs) * 1000;
    const prevFrameEndMs = accelHistory.length
      ? Number(accelHistory[accelHistory.length - 1].x || 0)
      : 0;
    frameEndMs = prevFrameEndMs + Math.max(frameDurationMs, 1);
  }

  pushHistoryPoint(accelHistory, {
    x: frameEndMs,
    rmsAx: rmsX,
    rmsAy: rmsY,
    rmsAz: rmsZ,
  }, accelHistoryLimit);

  renderAccelTrend();
  setText("accelXNow", `${rmsX.toFixed(2)} m/s²`);
  setText("accelYNow", `${rmsY.toFixed(2)} m/s²`);
  setText("accelZNow", `${rmsZ.toFixed(2)} m/s²`);
  setText("sampleRate", `${fs.toFixed(2)} Hz`);
  setText("sampleCount", frame.sample_count ?? xRaw.length);
  if (!ENABLE_WEB_SPECTRUM) {
    setText("fftXPeak", "-");
    setText("fftYPeak", "-");
    setText("fftZPeak", "-");
    return;
  }

  const fftX = radix2FftReal(xSamplesMps2, fs);
  const fftY = radix2FftReal(ySamplesMps2, fs);
  const fftZ = radix2FftReal(zSamplesMps2, fs);
  const nyquist = fs / 2;
  // Render the real positive-frequency FFT bins directly.
  const fftBarsX = fftX;
  const fftBarsY = fftY;
  const fftBarsZ = fftZ;
  const fftYMax = computeAutoFftYMax(fftBarsX, fftBarsY, fftBarsZ);
  const peakX = dominantPeak(fftX);
  const peakY = dominantPeak(fftY);
  const peakZ = dominantPeak(fftZ);
  const vrmsX = computeVelocityRmsMms(fftX);
  const vrmsY = computeVelocityRmsMms(fftY);
  const vrmsZ = computeVelocityRmsMms(fftZ);
  pushHistoryPoint(velocityHistory, {
    x: frameEndMs,
    vx: vrmsX,
    vy: vrmsY,
    vz: vrmsZ,
  }, velocityHistoryLimit);
  renderVelocityTrend();
  const dispX = computeDisplacementRmsUm(fftX);
  const dispY = computeDisplacementRmsUm(fftY);
  const dispZ = computeDisplacementRmsUm(fftZ);
  pushHistoryPoint(displacementHistory, {
    x: frameEndMs,
    dx: dispX,
    dy: dispY,
    dz: dispZ,
  }, displacementHistoryLimit);
  renderDisplacementTrend();

  drawBarChart("fftXChart", fftBarsX, {
    xMax: nyquist,
    yMax: fftYMax,
    xLabelLeft: "0 Hz",
    xLabelRight: `${Math.round(nyquist)} Hz`,
    yLabelTop: `${fftYMax.toFixed(2)} m/s²`,
    yLabelBottom: "0 m/s²",
    color: "#58d1ff",
    peakFreq: peakX?.x,
    peakAmp: peakX?.y,
    showPeakOverlay: false,
    unit: "m/s²",
  });
  drawBarChart("fftYChart", fftBarsY, {
    xMax: nyquist,
    yMax: fftYMax,
    xLabelLeft: "0 Hz",
    xLabelRight: `${Math.round(nyquist)} Hz`,
    yLabelTop: `${fftYMax.toFixed(2)} m/s²`,
    yLabelBottom: "0 m/s²",
    color: "#7ae582",
    peakFreq: peakY?.x,
    peakAmp: peakY?.y,
    showPeakOverlay: false,
    unit: "m/s²",
  });
  drawBarChart("fftZChart", fftBarsZ, {
    xMax: nyquist,
    yMax: fftYMax,
    xLabelLeft: "0 Hz",
    xLabelRight: `${Math.round(nyquist)} Hz`,
    yLabelTop: `${fftYMax.toFixed(2)} m/s²`,
    yLabelBottom: "0 m/s²",
    color: "#ffbf69",
    peakFreq: peakZ?.x,
    peakAmp: peakZ?.y,
    showPeakOverlay: false,
    unit: "m/s²",
  });
  setText("fftXPeak", peakX ? `${peakX.x.toFixed(1)} Hz | ${peakX.y.toFixed(3)} m/s²` : "-");
  setText("fftYPeak", peakY ? `${peakY.x.toFixed(1)} Hz | ${peakY.y.toFixed(3)} m/s²` : "-");
  setText("fftZPeak", peakZ ? `${peakZ.x.toFixed(1)} Hz | ${peakZ.y.toFixed(3)} m/s²` : "-");
}

async function saveStaConfig(event) {
  event.preventDefault();
  const status = document.getElementById("saveStatus");
  const body = new URLSearchParams({
    ssid: document.getElementById("ssid").value.trim(),
    password: document.getElementById("password").value,
  });

  if (status) {
    status.className = "status-line";
    status.textContent = "Đang lưu cấu hình...";
  }

  if (mockMode) {
    if (status) {
      status.classList.add("success");
      status.textContent = "Mock mode: đã giả lập lưu cấu hình STA.";
    }
    return;
  }

  try {
    const response = await fetch("/api/sta", {
      method: "POST",
      headers: { "Content-Type": "application/x-www-form-urlencoded" },
      body,
    });
    const data = await response.json();
    if (status) {
      status.classList.add(data.ok ? "success" : "error");
      status.textContent = data.ok ? "Đã lưu. Thiết bị sẽ reconnect STA." : `Lỗi: ${data.error || "unknown"}`;
    }
  } catch (error) {
    console.error(error);
    if (status) {
      status.classList.add("error");
      status.textContent = "Không gửi được cấu hình STA.";
    }
  }
}

async function saveSocketConfig(event) {
  event.preventDefault();
  const status = document.getElementById("socketStatus");
  const socketServerIpInput = document.getElementById("socketServerIp");
  const socketServerPortInput = document.getElementById("socketServerPort");
  const socketIp = String(socketServerIpInput?.value || "").trim();
  const socketPort = String(socketServerPortInput?.value || "").trim();
  const normalizedServer = normalizeSocketServerPayload(
    socketIp && socketPort ? `${socketIp}:${socketPort}` : socketIp,
  );
  const body = new URLSearchParams({
    server: normalizedServer,
    token: "",
  });

  if (status) {
    status.className = "status-line";
    status.textContent = "Đang lưu Socket Server...";
  }

  if (mockMode) {
    if (status) {
      status.classList.add("success");
      status.textContent = "Mock mode: đã giả lập lưu Socket Server.";
    }
    return;
  }

  try {
    const response = await fetch("/api/socket", {
      method: "POST",
      headers: { "Content-Type": "application/x-www-form-urlencoded" },
      body,
    });
    const data = await response.json();
    if (status) {
      status.classList.add(data.ok ? "success" : "error");
      status.textContent = data.ok ? "Đã lưu Socket Server." : `Lỗi: ${data.error || "unknown"}`;
    }
  } catch (error) {
    console.error(error);
    if (status) {
      status.classList.add("error");
      status.textContent = "Không gửi được cấu hình Socket Server.";
    }
  }
}

async function requestCapture(silent = false) {
  const button = document.getElementById("captureBtn");
  if (button) {
    button.disabled = true;
    button.classList.add("loading");
  }
  if (!silent) {
    setStatusLine("captureStatus", "Đang gửi lệnh capture...", "");
  }

  if (mockMode) {
    setStatusLine("captureStatus", "Mock mode: capture giả lập thành công.", "success");
    if (button) {
      button.disabled = false;
      button.classList.remove("loading");
    }
    lastCaptureRequestMs = Date.now();
    return;
  }

  try {
    const response = await fetch("/api/capture", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: "{}",
    });
    const data = await response.json();

    if (!response.ok || !data.ok) {
      setStatusLine("captureStatus", `Capture lỗi: ${data.error || response.status}`, "error");
      return;
    }

    lastCaptureRequestMs = Date.now();
    const state = data.state || "queued";
    const message = state === "capturing"
      ? "Thiết bị đang đo frame."
      : state === "pending"
        ? "Lệnh capture đã chờ sẵn."
        : state === "interval_mode"
          ? "Thiết bị đang chạy capture theo interval, không cần queue thủ công."
          : "Đã gửi lệnh capture.";
    if (!silent) {
      setStatusLine("captureStatus", message, "success");
    }
  } catch (error) {
    console.error(error);
    setStatusLine("captureStatus", "Không gửi được lệnh capture.", "error");
  } finally {
    if (button) {
      button.disabled = false;
      button.classList.remove("loading");
    }
  }
}

async function requestCalibration() {
  const button = document.getElementById("calibBtn");
  if (button) {
    button.disabled = true;
    button.classList.add("loading");
  }
  setStatusLine("captureStatus", "Đang gửi lệnh offset...", "");

  if (mockMode) {
    setStatusLine("captureStatus", "Mock mode: offset giả lập thành công.", "success");
    if (button) {
      button.disabled = false;
      button.classList.remove("loading");
    }
    return;
  }

  try {
    const response = await fetch("/api/calibrate", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: "{}",
    });
    const data = await response.json();
    if (!response.ok || !data.ok) {
      setStatusLine("captureStatus", `Offset lỗi: ${data.error || response.status}`, "error");
      return;
    }

    setStatusLine("captureStatus", "Đã gửi lệnh offset zero.", "success");
  } catch (error) {
    console.error(error);
    setStatusLine("captureStatus", "Không gửi được lệnh offset.", "error");
  } finally {
    if (button) {
      button.disabled = false;
      button.classList.remove("loading");
    }
  }
}

async function pollLoop() {
  if (mockMode) {
    const statusData = createMockStatus();
    const frameData = createMockFrame();
    renderSystemStatus(statusData);
    renderFrame(frameData);
    renderTerminalLogs(
      [
        "[MOCK] ESP8266 terminal preview",
        `[MOCK] uptime=${statusData.uptime_sec}s`,
        `[MOCK] STA=${statusData.sta_connected ? "connected" : "disconnected"} RSSI=${statusData.sta_rssi_dbm}dBm`,
        `[MOCK] sample_rate=${Number(statusData.frame_fs || 0).toFixed(2)}Hz`,
      ].join("\n"),
      true
    );
    setLiveState(true, "Demo data (Mock)");
    pollTimer = setTimeout(pollLoop, 1200);
    return;
  }

  if (!ENABLE_STATUS_POLL) {
    if (!ENABLE_FRAME_FETCH) {
      renderTerminalLogs("// Polling OFF (no API requests)");
      setLiveState(false, "Polling OFF (no API requests)");
      pollTimer = setTimeout(pollLoop, 2000);
      return;
    }
    try {
      const frameResponse = await fetch("/api/frame", { cache: "no-store" });
      const frameData = await frameResponse.json();
      renderFrame(frameData);
      setLiveState(true, "Frame-only mode");
    } catch (error) {
      console.error(error);
      setLiveState(false, "Frame-only: disconnected");
    }
    pollTimer = setTimeout(pollLoop, 2000);
    return;
  }

  try {
    const statusResponse = await fetch("/api/status", { cache: "no-store" });
    const statusData = await statusResponse.json();
    let frameData = null;
    if (ENABLE_FRAME_FETCH) {
      const frameCursor = Number(statusData.frame_seq || 0);
      const shouldFetchFrame = Boolean(statusData.frame_ready) && frameCursor !== latestFrameSeq;
      if (shouldFetchFrame) {
        const frameResponse = await fetch("/api/frame", { cache: "no-store" });
        frameData = await frameResponse.json();
        latestFrameSeq = frameCursor;
      }
    }

    renderSystemStatus(statusData);
    if (frameData) {
      renderFrame(frameData);
    }

    const now = Date.now();
    if (
      ENABLE_AUTO_CAPTURE &&
      statusData.sensor_online &&
      statusData.calibration_done &&
      !statusData.calibration_pending &&
      !statusData.calibration_in_progress &&
      !statusData.capture_pending &&
      !statusData.capture_in_progress &&
      now - lastCaptureRequestMs >= 1200
    ) {
      requestCapture(true);
    }

    setLiveState(true, "Đang đồng bộ");
  } catch (error) {
    console.error(error);
    if (isLocalPreviewHost) {
      mockMode = true;
      setLiveState(true, "Demo data (Mock)");
    } else {
      setLiveState(false, "Mất kết nối");
    }
  } finally {
    pollTimer = setTimeout(pollLoop, 2000);
  }
}

if (!window.__VIBRATION_APP_BOOTED__) {
  window.__VIBRATION_APP_BOOTED__ = true;
  initAlpineBridge();
  if (!ENABLE_FRAME_FETCH) {
    const accelPanel = document.getElementById("accelPanel");
    if (accelPanel) {
      accelPanel.style.display = "none";
    }
    const fftPanel = document.getElementById("fftPanel");
    if (fftPanel) {
      fftPanel.style.display = "none";
    }
    setStatusLine("captureStatus", "Frame fetch đang tắt để test ổn định (/api/status only).", "");
  }
  if (!ENABLE_WEB_SPECTRUM) {
    const fftPanel = document.getElementById("fftPanel");
    if (fftPanel) {
      fftPanel.style.display = "none";
    }
  }
  document.getElementById("staForm")?.addEventListener("submit", saveStaConfig);
  document.getElementById("socketForm")?.addEventListener("submit", saveSocketConfig);
  document.getElementById("otaForm")?.addEventListener("submit", uploadOtaFirmware);
  document.getElementById("calibBtn")?.addEventListener("click", requestCalibration);
  document.querySelectorAll("[data-trend-mode]").forEach((button) => {
    button.addEventListener("click", () => setAccelTrendMode(button.dataset.trendMode));
  });
  document.getElementById("dataPackagesBtn")?.addEventListener("click", () => {
    const status = document.getElementById("dataPackagesStatus");
    if (status) {
      status.className = "status-line";
      status.textContent = "";
    }
    renderDataPackagesExamples();
    setDataPackagesModalVisible(true);
  });
  document.getElementById("dataPackagesCloseBtn")?.addEventListener("click", () => setDataPackagesModalVisible(false));
  document.getElementById("dataPackagesCancelBtn")?.addEventListener("click", () => setDataPackagesModalVisible(false));
  document.getElementById("dataPackagesForm")?.addEventListener("submit", saveDataPackagesConfig);
  document.getElementById("dataPackagesModal")?.addEventListener("click", (event) => {
    if (event.target?.id === "dataPackagesModal") {
      setDataPackagesModalVisible(false);
    }
  });
  document.addEventListener("keydown", (event) => {
    if (event.key === "Escape" && dataPackagesModalOpen) {
      setDataPackagesModalVisible(false);
    }
  });
  bindDataPackagesPreviewListeners();
  syncDataPackagesControlState();
  renderOtaStatusFromData({
    ota_in_progress: false,
    ota_has_result: false,
    ota_last_success: false,
    ota_reboot_pending: false,
    ota_bytes_received: 0,
    ota_total_bytes: 0,
    ota_error: "",
  });

  drawEmptyState("accelChart", "Waiting for frame");
  drawEmptyState("displacementChart", "Waiting for frame");
  drawEmptyState("tempChart", "Waiting for temperature", { minHeight: 150, fixedHeight: 150 });
  if (ENABLE_WEB_SPECTRUM) {
    drawEmptyState("fftXChart", "Waiting for frame");
    drawEmptyState("fftYChart", "Waiting for frame");
    drawEmptyState("fftZChart", "Waiting for frame");
  } else {
    setText("fftXPeak", "-");
    setText("fftYPeak", "-");
    setText("fftZPeak", "-");
  }
  syncAccelTrendModeButtons();
  pollLoop();
  if (ENABLE_WEB_TERMINAL) {
    terminalPollLoop();
  }
}
  </script>
  <script>
    (() => {
      const slot = document.getElementById("inlineJsSlot");
      if (!slot || !slot.textContent.includes("__INLINE_JS__")) {
        return;
      }
      const script = document.createElement("script");
      script.src = "./app.js";
      script.defer = true;
      document.body.appendChild(script);
    })();
  </script>
</body>

</html>

)WEB_HTML";
