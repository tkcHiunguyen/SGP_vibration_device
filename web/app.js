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