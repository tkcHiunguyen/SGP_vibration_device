#include <Arduino.h>
#include <DallasTemperature.h>
#include <EEPROM.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <OneWire.h>
#include <Updater.h>
#include <WiFiClientSecureBearSSL.h>
#include <Wire.h>
#include <stdarg.h>

#include <memory>
#include <new>

#include "firmware_version.h"
#include "web_page.h"

#ifndef ENABLE_SOCKET_IO
#define ENABLE_SOCKET_IO 0
#endif

#if ENABLE_SOCKET_IO
#include <SocketIOclient.h>
#include <WebSocketsClient.h>

class BinarySocketIOclient : public SocketIOclient {
 public:
     using WebSocketsClient::sendBIN;
};
#else
enum socketIOmessageType_t : uint8_t {
     sIOtype_DISCONNECT = 0,
     sIOtype_CONNECT = 1,
     sIOtype_EVENT = 2,
     sIOtype_BINARY_EVENT = 5,
};

class SocketIOclient {
 public:
     bool sendEVENT(String&) { return true; }
     bool sendEVENT(const String&) { return true; }
     void disconnect() {}
     void begin(const char*, uint16_t, const char*) {}
     void beginSSL(const char*, uint16_t, const char*) {}
     bool send(socketIOmessageType_t, const char*) { return true; }
     bool send(socketIOmessageType_t, String&) { return true; }
     bool sendBIN(const uint8_t*, size_t) { return true; }

     template <typename Handler>
     void onEvent(Handler) {}

     void loop() {}
};
#endif

namespace {
     // ===== ADXL345 / I2C =====
     constexpr uint8_t I2C_SDA_PIN = 12;        // D6
     constexpr uint8_t I2C_SCL_PIN = 14;        // D5
     constexpr uint8_t ADXL_CS_LEVEL_PIN = 5;   // D1 (force HIGH for I2C mode)
     constexpr uint8_t ADXL_SDO_LEVEL_PIN = 4;  // D2 (force LOW for addr 0x53)

     constexpr uint8_t ADXL345_ADDR = 0x53;
     constexpr uint8_t REG_DEVID = 0x00;
     constexpr uint8_t REG_BW_RATE = 0x2C;
     constexpr uint8_t REG_POWER_CTL = 0x2D;
     constexpr uint8_t REG_DATA_FORMAT = 0x31;
     constexpr uint8_t REG_DATAX0 = 0x32;
     constexpr uint8_t REG_FIFO_CTL = 0x38;
     constexpr uint8_t REG_FIFO_STATUS = 0x39;

     constexpr size_t FFT_SIZE = 1024;
     // 0x03 = +/-16g, 0x02 = +/-8g
     constexpr uint8_t RANGE_BITS = 0x03;
     constexpr bool ENABLE_UART_FRAME = false;
     constexpr bool ENABLE_TEMP_LOG = false;
#ifndef VERSION_FIRMWARE
#define VERSION_FIRMWARE "1.0.0"
#endif
     constexpr const char* kVersionFirmware = VERSION_FIRMWARE;
#ifndef I2C_CLOCK_HZ
#define I2C_CLOCK_HZ 400000UL
#endif
#ifndef CAPTURE_PROGRESS_TIMEOUT_MS
#define CAPTURE_PROGRESS_TIMEOUT_MS 2500UL
#endif
#ifndef CAPTURE_HARD_TIMEOUT_MS
#define CAPTURE_HARD_TIMEOUT_MS 6000UL
#endif
#ifndef PERIODIC_CAPTURE_INTERVAL_MS
#define PERIODIC_CAPTURE_INTERVAL_MS 5000UL
#endif
#ifndef HEARTBEAT_LED_PIN
#ifdef LED_BUILTIN
#define HEARTBEAT_LED_PIN LED_BUILTIN
#else
#define HEARTBEAT_LED_PIN 2
#endif
#endif
#ifndef HEARTBEAT_LED_ACTIVE_LOW
#define HEARTBEAT_LED_ACTIVE_LOW 1
#endif
     constexpr uint32_t kI2cClockHz = static_cast<uint32_t>(I2C_CLOCK_HZ);
     constexpr uint32_t kCaptureProgressTimeoutMs = static_cast<uint32_t>(CAPTURE_PROGRESS_TIMEOUT_MS);
     constexpr uint32_t kCaptureHardTimeoutMs = static_cast<uint32_t>(CAPTURE_HARD_TIMEOUT_MS);
     constexpr uint32_t kPeriodicCaptureIntervalMs = static_cast<uint32_t>(PERIODIC_CAPTURE_INTERVAL_MS);
     constexpr uint8_t kHeartbeatLedPin = static_cast<uint8_t>(HEARTBEAT_LED_PIN);
     constexpr bool kHeartbeatLedActiveLow = (HEARTBEAT_LED_ACTIVE_LOW != 0);
     constexpr uint32_t kHeartbeatLedPulseIntervalMs = 3000;
     constexpr uint32_t kHeartbeatLedPulseDurationMs = 70;
     constexpr uint32_t kSocketSendPulseDurationMs = 45;

     constexpr uint8_t TEMP_SENSOR_PIN = 13;  // D7

     // frameXBuf/Y/Z are the single time-domain sample buffers.
     // They hold raw ADXL samples during capture, then offset-corrected samples after processing.

     // ===== Device identity =====
     uint8_t deviceUuid[16] = {0};
     char deviceUuidText[37] = {0};

     // ===== WiFi AP+STA =====
     constexpr const char* kApSsidPrefix = "Vibration-";
     constexpr const char* kApPassword = "12345678";
     constexpr const char* kDefaultStaSsid = "";
     constexpr const char* kDefaultStaPassword = "";
     constexpr const char* kDefaultSocketServerUrl = "http://192.168.7.47:8080";
     constexpr uint16_t kHttpPort = 80;
     constexpr uint32_t kStaReconnectIntervalMs = 5000;
     constexpr uint32_t kStaReconnectIntervalDisconnectedMs = 30000;
     constexpr uint32_t kStaReconnectIntervalConnectionLostMs = 15000;
     constexpr uint32_t kStaReconnectIntervalNoSsidMs = 30000;
     constexpr uint32_t kStaReconnectIntervalAuthFailMs = 30000;
     constexpr uint32_t kLinkStableDurationMs = 3000;
     constexpr uint32_t kStaStartupTimeoutMs = 20000;
     constexpr uint32_t kStaWatchdogDisconnectMs = 5UL * 60UL * 1000UL;
     constexpr uint32_t kStaWatchdogRestartMs = 15UL * 60UL * 1000UL;
     constexpr uint32_t kSocketReconnectIntervalMs = 15000;
     constexpr uint32_t kSocketReconnectIntervalDuringHttpMs = 30000;
     constexpr uint32_t kSocketDisconnectLogMinIntervalMs = 1500;
     constexpr uint32_t kSocketHeartbeatIntervalMs = 30000;
     constexpr uint32_t kDefaultSocketTelemetryIntervalMs = 10000;
     constexpr uint32_t kMinSocketTelemetryIntervalMs = 10000;
     constexpr uint32_t kMaxSocketTelemetryIntervalMs = 3600000;
     constexpr uint32_t kDefaultSocketMetadataIntervalMs = 60000;
     constexpr uint32_t kSocketLoopIntervalMs = 25;
     constexpr uint32_t kSocketLoopIntervalDuringHttpMs = 150;
     constexpr uint32_t kSocketUiActivityWindowMs = 1200;
     constexpr size_t kSocketCommandPayloadMaxBytes = 1024;
     constexpr size_t kSocketOtaAckHistorySize = 16;
     // Telemetry payload guardrails to keep ESP8266 memory stable.
     constexpr size_t kSocketTelemetryPayloadHardLimitBytes = 32768;
     constexpr uint32_t kSocketTelemetryDropLogIntervalMs = 10000;
     constexpr bool kSocketHeartbeatOnly = false;
     constexpr bool kEnableSocketIo = (ENABLE_SOCKET_IO != 0);
     constexpr uint32_t kOtaRebootDelayMs = 2000;
     constexpr bool kEnableHttpLogs = false;
     constexpr bool kEnableWifiLogs = true;
     constexpr bool kEnableAdxlConfigLogs = false;
     constexpr bool kEnableCaptureLogs = false;
     constexpr bool kEnableSoftApFallback = true;
     constexpr bool kKeepSoftApWhenStaConnected = false;
     constexpr bool kEnableWebTerminal = false;
     constexpr size_t kTerminalLogCapacity = kEnableWebTerminal ? 2048 : 1;
     constexpr size_t kTerminalLogApiChunkBytes = kEnableWebTerminal ? 256 : 1;
     static_assert((kTerminalLogCapacity & (kTerminalLogCapacity - 1)) == 0, "kTerminalLogCapacity must be power-of-two");
     constexpr size_t kTerminalLogCapacityMask = kTerminalLogCapacity - 1;
     constexpr bool kEnableAutoAxisCalibration = false;
     constexpr uint32_t kAutoAxisCalibrationIntervalMs = 2UL * 60UL * 1000UL;
     constexpr uint32_t kAutoAxisCalibrationRetryMs = 60UL * 1000UL;
     constexpr float kAutoAxisCalibrationMeanDeltaThresholdLsb = 24.0f;
     constexpr float kCalibrationStillStdThresholdLsb = 18.0f;
     constexpr float kCalibrationPeakThresholdLsb = 96.0f;
     constexpr uint8_t kSocketSpectrumAxisCount = 3;
     constexpr size_t kSocketSpectrumBinCount = FFT_SIZE / 2;
     constexpr float kSocketSpectrumValueScale = 256.0f;
     constexpr float kTwoPi = 6.28318530718f;
     constexpr float kDisplacementRmsBandMinHz = 2.0f;
     constexpr float kDisplacementRmsBandMaxHz = 500.0f;
     constexpr float kVelocityRmsBandMinHz = 10.0f;
     constexpr float kVelocityRmsBandMaxHz = 1000.0f;
     constexpr float kLsbPerG = 256.0f;
     constexpr float kAdxlGainX = 1.24f;
     constexpr float kAdxlGainY = 1.19f;
     constexpr float kAdxlGainZ = 1.66f;
     constexpr const char* kSensorVersion = "1.1.0";
     constexpr const char* kMetadataSite = "s9-site-1774410483072";
     constexpr const char* kMetadataZone = "rollout";
     constexpr float kGravityMps2 = 9.80665f;
     constexpr size_t kEepromSize = 768;
     constexpr size_t kEepromDataPackagesOffset = 320;
     constexpr uint8_t kDataPackagesMagic0 = 'D';
     constexpr uint8_t kDataPackagesMagic1 = 'P';
     constexpr uint8_t kDataPackagesMagic2 = 'K';
     constexpr uint8_t kDataPackagesMagic3 = 'G';
     constexpr uint8_t kDataPackagesStorageVersion = 3;
     constexpr size_t kEepromMetadataOffset = 384;
     constexpr uint8_t kMetadataMagic0 = 'M';
     constexpr uint8_t kMetadataMagic1 = 'D';
     constexpr uint8_t kMetadataMagic2 = 'T';
     constexpr uint8_t kMetadataMagic3 = 'A';
     constexpr uint8_t kMetadataStorageVersion = 2;
     constexpr size_t kMetadataFieldStorageLen = 64;
     constexpr size_t kMetadataFieldMaxLen = kMetadataFieldStorageLen - 1;
     constexpr size_t kFrameHttpDecimation = 1;  // Full-resolution frame for 512 FFT bins on the web UI.
     const IPAddress kApIp(192, 168, 5, 55);
     const IPAddress kApGateway(192, 168, 5, 55);
     const IPAddress kApSubnet(255, 255, 255, 0);

     using HttpServer = ESP8266WebServer;
     HttpServer server(kHttpPort);
     String staSsid;
     String staPassword;
     String apSsid;
     bool staConnectRequested = false;
     uint32_t lastWifiMaintenanceMs = 0;
     uint32_t lastStaConnectAttemptMs = 0;
     uint32_t staDisconnectedSinceMs = 0;
     bool staWatchdogRestartArmed = true;
     int lastStaStatus = -1;
     String socketServerUrl;
     String socketToken;
     String socketDeviceId;
     String socketHost;
     String socketPath;
     uint16_t socketPort = 0;
     bool socketSecure = false;
     bool socketConfigured = false;
     bool socketConnected = false;
     bool socketServicePausedForWifi = false;
     uint32_t lastSocketConnectAttemptMs = 0;
     uint32_t lastSocketHeartbeatMs = 0;
     uint32_t lastSocketTelemetryMs = 0;
     uint32_t lastSocketMetadataMs = 0;
     uint32_t lastSocketServiceMs = 0;
     uint32_t lastSocketTelemetryDropLogMs = 0;
     uint32_t lastSpectrumFrameSeqSent = 0;
     uint32_t lastHttpActivityMs = 0;
     uint32_t lastSocketDisconnectLogMs = 0;
     uint32_t socketDisconnectSuppressedCount = 0;
     bool socketCommandAckPending = false;
     char socketPendingCommandId[96] = {0};
     bool socketOtaCommandPending = false;
     char socketPendingOtaCommandId[96] = {0};
     uint32_t socketOtaAckHistoryHashes[kSocketOtaAckHistorySize] = {0};
     size_t socketOtaAckHistoryCount = 0;
     size_t socketOtaAckHistoryHead = 0;
     char socketPendingOtaUrl[320] = {0};
     char socketPendingOtaTargetVersion[32] = {0};
     bool otaInProgress = false;
     bool otaHasResult = false;
     bool otaLastSuccess = false;
     bool otaRebootPending = false;
     uint32_t otaStartMs = 0;
     uint32_t otaEndMs = 0;
     uint32_t otaRebootAtMs = 0;
     uint32_t otaBytesReceived = 0;
     uint32_t otaTotalBytes = 0;
     char otaLastError[96] = {0};
     char terminalLogBuffer[kTerminalLogCapacity] = {0};
     size_t terminalLogWritePos = 0;
     size_t terminalLogUsed = 0;
     uint32_t terminalLogTotalBytes = 0;
     struct DataPackagesConfig {
          bool telemetryEnabled = true;
          bool includeVibration = true;
          bool includeTemperature = true;
          bool includeAx = true;
          bool includeAy = true;
          bool includeAz = true;
          bool includeSignal = true;
          bool includeSpectrumX = true;
          bool includeSpectrumY = true;
          bool includeSpectrumZ = true;
          uint32_t telemetryIntervalMs = kDefaultSocketTelemetryIntervalMs;
          bool connectionEnabled = true;
          uint32_t connectionIntervalMs = kSocketHeartbeatIntervalMs;
          bool metadataEnabled = true;
          bool includeMetaFirmware = true;
          bool includeMetaSensor = true;
          bool includeMetaSite = true;
          bool includeMetaZone = true;
          bool includeMetaUuid = true;
          bool includeMetaDeviceId = true;
          uint32_t metadataIntervalMs = kDefaultSocketMetadataIntervalMs;
     };
     DataPackagesConfig dataPackagesConfig;
     String metadataFirmwareName = String("ESP8266");
     String metadataFirmwareVersion = String(kVersionFirmware);
     String metadataSensorVersion = String(kSensorVersion);
     String metadataSite = String(kMetadataSite);
     String metadataZone = String(kMetadataZone);
#if ENABLE_SOCKET_IO
     BinarySocketIOclient socketIO;
#else
     SocketIOclient socketIO;
#endif

     // ===== Runtime metrics for web =====
     bool sensorOnline = false;
     bool adxlFaultLatched = false;
     uint32_t statusSeq = 0;
     uint32_t bootMs = 0;
     float accelXG = 0.0f;
     float accelYG = 0.0f;
     float accelZG = 0.0f;
     float velocityXRmsMms = 0.0f;
     float velocityYRmsMms = 0.0f;
     float velocityZRmsMms = 0.0f;
     float velocityRmsMms = 0.0f;
     float velocityRmsEffectiveBandMaxHz = 0.0f;
     bool velocityRmsBandLimited = false;
     uint32_t droppedSamples = 0;
     bool droppedSamplesEstimated = true;
     uint32_t fifoOverrunCount = 0;
     uint32_t captureTimeoutCount = 0;
     uint32_t i2cReadErrorCount = 0;
     float frameFsHz = 0.0f;
     float temperatureC = 0.0f;
     bool temperatureAvailable = false;
     bool samplingStarted = false;
     uint32_t transportStableSinceMs = 0;
     bool staTimeoutNotified = false;
     bool staConnectedLogged = false;
     bool staDisconnectedLogged = false;
     bool captureRequested = false;
     bool captureInProgress = false;
     bool calibrationRequested = false;
     bool calibrationInProgress = false;
     bool calibrationDone = false;
     bool calibrationRequestedByAuto = false;
     uint32_t lastCalibrationAppliedMs = 0;
     uint32_t lastCalibrationAttemptMs = 0;
     uint32_t latestFrameSeq = 0;
     uint32_t latestFrameEndMs = 0;
     bool latestFrameAvailable = false;
     uint32_t latestRawFrameSeq = 0;
     float latestRawMeanX = 0.0f;
     float latestRawMeanY = 0.0f;
     float latestRawMeanZ = 0.0f;
     bool autoCalibHasReferenceMean = false;
     uint32_t autoCalibReferenceFrameSeq = 0;
     float autoCalibReferenceMeanX = 0.0f;
     float autoCalibReferenceMeanY = 0.0f;
     float autoCalibReferenceMeanZ = 0.0f;
     uint32_t lastSocketTelemetryFrameSeqSent = 0;
     int16_t frameXBuf[FFT_SIZE];
     int16_t frameYBuf[FFT_SIZE];
     int16_t frameZBuf[FFT_SIZE];
     float offsetXRaw = 0.0f;
     float offsetYRaw = 0.0f;
     float offsetZRaw = 0.0f;
     bool heartbeatLedInitialized = false;
     bool heartbeatLedPulseActive = false;
     uint32_t heartbeatLedPulseUntilMs = 0;
     uint32_t lastHeartbeatLedPulseMs = 0;
#if ENABLE_SOCKET_IO
     bool socketSpectrumTransferActive = false;
     uint32_t socketSpectrumFrameSeq = 0;
     float socketSpectrumSampleRateHz = 0.0f;
     float socketSpectrumBinHz = 0.0f;
     float socketSpectrumMeanXRaw = 0.0f;
     float socketSpectrumMeanYRaw = 0.0f;
     float socketSpectrumMeanZRaw = 0.0f;
     uint8_t socketSpectrumAxisIndex = 0;
     String socketSpectrumDeviceId;
     String socketSpectrumTelemetryUuid;
     uint16_t socketSpectrumAxisValues[kSocketSpectrumBinCount] = {0};
     float socketSpectrumFftReal[FFT_SIZE] = {0.0f};
     float socketSpectrumFftImag[FFT_SIZE] = {0.0f};
#endif

     OneWire oneWire(TEMP_SENSOR_PIN);
     DallasTemperature tempSensors(&oneWire);
     bool tempSensorPresent = false;
     bool tempConversionInProgress = false;
     uint32_t tempConversionStartMs = 0;

     // ===== Optional UART frame (kept for debug compatibility) =====
     constexpr uint32_t FRAME_MAGIC = 0xA55A5AA5u;
     constexpr uint16_t FRAME_VERSION = 2u;
     uint32_t frameSeq = 0;

#include "modules/runtime_common.ipp"
#include "modules/adxl_and_parsing.ipp"
#include "modules/socket_pipeline.ipp"
#include "modules/system_services.ipp"
#include "modules/http_api.ipp"
#include "modules/capture_pipeline.ipp"

}  // namespace

void setup() {
     Serial.begin(115200);
     delay(500);
     setupHeartbeatLed();

     bootMs = millis();
     buildDeviceUuid();

     logPrintln();
     logPrintln("ADXL345 AP+STA Web mode init (ESP8266 only)...");
     logPrintf("UUID: %s\n", deviceUuidText);

     setupWifiApSta();
     const String macDeviceId = resolveDefaultDeviceId();
     {
          StateLock lock;
          socketDeviceId = macDeviceId;
          metadataFirmwareName = macDeviceId;
     }
     if (kEnableSocketIo) {
          socketIO.onEvent(socketIoEvent);
     }
     applySocketConfig(false);
     setupWebServer();
     setupTemperatureSensor();

     if (kEnableWifiLogs) {
          logPrintf("[WiFi] AP SSID: %s\n", apSsid.c_str());
          logPrintf("[WiFi] AP IP: %s\n", WiFi.softAPIP().toString().c_str());
     }
     if (!staSsid.isEmpty()) {
          logPrintf("STA target: %s\n", staSsid.c_str());
     }
     if (kEnableSocketIo) {
          logPrintf("Socket deviceId: %s\n", socketDeviceId.c_str());
          if (!socketServerUrl.isEmpty()) {
               logPrintf("Socket server: %s\n", socketServerUrl.c_str());
          }
     } else {
          logPrintln("[SIO] Socket.IO disabled in firmware build.");
     }
     logPrintln("[SYS] Waiting for transport stability before starting sensor capture...");
}

void loop() {
     networkLoopStep();
     sensorLoopStep();
     updateHeartbeatLed();
     cooperativeDelayMs(2);
}
