     String buildStatusJson() {
          const bool staConnected = WiFi.status() == WL_CONNECTED;
          const unsigned long uptimeSec = (millis() - bootMs) / 1000UL;
          const uint32_t freeHeap = ESP.getFreeHeap();
          const uint32_t heapTotal = platformHeapTotal(freeHeap);
          const uint32_t largestBlock = platformLargestHeapBlock();
          const uint32_t flashTotal = ESP.getFlashChipSize();
          const uint32_t flashUsed = ESP.getSketchSize();
          const uint32_t flashFree = ESP.getFreeSketchSpace();
          const int32_t staRssiDbm = staConnected ? WiFi.RSSI() : 0;
          const char* staSignalQuality = staConnected ? wifiSignalQualityText(staRssiDbm) : "Disconnected";
          const IPAddress staIpAddr = staConnected ? WiFi.localIP() : IPAddress(0, 0, 0, 0);
          const IPAddress apIpAddr = WiFi.softAPIP();
          const bool apReady = !(apIpAddr[0] == 0 && apIpAddr[1] == 0 && apIpAddr[2] == 0 && apIpAddr[3] == 0);
          const String mode = wifiModeText();
          const uint32_t resetReasonCode = platformResetReasonCode();

          bool sensorOnlineSnapshot = false;
          float accelXGSnapshot = 0.0f;
          float accelYGSnapshot = 0.0f;
          float accelZGSnapshot = 0.0f;
          float frameFsHzSnapshot = 0.0f;
          uint32_t statusSeqSnapshot = 0;
          uint32_t latestFrameSeqSnapshot = 0;
          uint32_t latestFrameEndMsSnapshot = 0;
          bool latestFrameAvailableSnapshot = false;
          bool captureRequestedSnapshot = false;
          bool captureInProgressSnapshot = false;
          bool calibrationRequestedSnapshot = false;
          bool calibrationInProgressSnapshot = false;
          bool calibrationDoneSnapshot = false;
          float temperatureCSnapshot = 0.0f;
          bool temperatureAvailableSnapshot = false;
          bool socketConnectedSnapshot = false;
          String socketServerSnapshot;
          String socketDeviceIdSnapshot;
          String staSsidSnapshot;
          String metadataFirmwareSnapshot;
          String metadataFirmwareVersionSnapshot;
          String metadataSensorSnapshot;
          String metadataSiteSnapshot;
          String metadataZoneSnapshot;
          DataPackagesConfig dataPackagesSnapshot;
          bool otaInProgressSnapshot = false;
          bool otaHasResultSnapshot = false;
          bool otaLastSuccessSnapshot = false;
          bool otaRebootPendingSnapshot = false;
          uint32_t otaStartMsSnapshot = 0;
          uint32_t otaEndMsSnapshot = 0;
          uint32_t otaBytesReceivedSnapshot = 0;
          uint32_t otaTotalBytesSnapshot = 0;
          String otaErrorSnapshot;

          {
               StateLock lock;
               sensorOnlineSnapshot = sensorOnline;
               accelXGSnapshot = accelXG;
               accelYGSnapshot = accelYG;
               accelZGSnapshot = accelZG;
               frameFsHzSnapshot = frameFsHz;
               statusSeqSnapshot = ++statusSeq;
               latestFrameSeqSnapshot = latestFrameSeq;
               latestFrameEndMsSnapshot = latestFrameEndMs;
               latestFrameAvailableSnapshot = latestFrameAvailable;
               captureRequestedSnapshot = captureRequested;
               captureInProgressSnapshot = captureInProgress;
               calibrationRequestedSnapshot = calibrationRequested;
               calibrationInProgressSnapshot = calibrationInProgress;
               calibrationDoneSnapshot = calibrationDone;
               temperatureCSnapshot = temperatureC;
               temperatureAvailableSnapshot = temperatureAvailable;
               socketConnectedSnapshot = socketConnected;
               socketServerSnapshot = socketServerUrl;
               socketDeviceIdSnapshot = socketDeviceId;
               staSsidSnapshot = staSsid;
               metadataFirmwareSnapshot = metadataFirmwareName;
               metadataFirmwareVersionSnapshot = metadataFirmwareVersion;
               metadataSensorSnapshot = metadataSensorVersion;
               metadataSiteSnapshot = metadataSite;
               metadataZoneSnapshot = metadataZone;
               dataPackagesSnapshot = dataPackagesConfig;
               otaInProgressSnapshot = otaInProgress;
               otaHasResultSnapshot = otaHasResult;
               otaLastSuccessSnapshot = otaLastSuccess;
               otaRebootPendingSnapshot = otaRebootPending;
               otaStartMsSnapshot = otaStartMs;
               otaEndMsSnapshot = otaEndMs;
               otaBytesReceivedSnapshot = otaBytesReceived;
               otaTotalBytesSnapshot = otaTotalBytes;
               otaErrorSnapshot = String(otaLastError);
          }

          char staIpBuf[16];
          char apIpBuf[16];
          snprintf(
              staIpBuf,
              sizeof(staIpBuf),
              "%u.%u.%u.%u",
              staConnected ? staIpAddr[0] : 0,
              staConnected ? staIpAddr[1] : 0,
              staConnected ? staIpAddr[2] : 0,
              staConnected ? staIpAddr[3] : 0);
          snprintf(
              apIpBuf,
              sizeof(apIpBuf),
              "%u.%u.%u.%u",
              apReady ? apIpAddr[0] : 0,
              apReady ? apIpAddr[1] : 0,
              apReady ? apIpAddr[2] : 0,
              apReady ? apIpAddr[3] : 0);

          char tempText[16];
          if (temperatureAvailableSnapshot) {
               snprintf(tempText, sizeof(tempText), "%.2f", temperatureCSnapshot);
          } else {
               strncpy(tempText, "no data", sizeof(tempText) - 1);
               tempText[sizeof(tempText) - 1] = '\0';
          }

          String json;
          json.reserve(2200);
          bool first = true;
          auto appendKey = [&](const char* key) {
               if (!first) {
                    json += ",";
               }
               first = false;
               json += "\"";
               json += key;
               json += "\":";
          };
          auto appendBool = [&](const char* key, bool value) {
               appendKey(key);
               json += value ? "true" : "false";
          };
          auto appendNum = [&](const char* key, const String& value) {
               appendKey(key);
               json += value;
          };
          auto appendString = [&](const char* key, const String& value) {
               appendKey(key);
               json += "\"";
               json += jsonEscape(value);
               json += "\"";
          };

          json += "{";
          appendNum("seq", String(static_cast<unsigned long>(statusSeqSnapshot)));
          appendNum("uptime_sec", String(uptimeSec));
          appendString("wifi_mode", mode);
          appendBool("sta_connected", staConnected);
          appendString("sta_ip", staConnected ? String(staIpBuf) : String("-"));
          appendNum("sta_rssi_dbm", String(static_cast<long>(staRssiDbm)));
          appendString("sta_signal_quality", String(staSignalQuality));
          appendString("sta_target_ssid", staSsidSnapshot);
          appendString("ap_ip", apReady ? String(apIpBuf) : String("-"));
          appendNum("reset_reason", String(static_cast<unsigned long>(resetReasonCode)));
          appendString("uuid", String(deviceUuidText));
          appendString("firmware_name", metadataFirmwareSnapshot);
          appendString("version_firmware", metadataFirmwareVersionSnapshot);
          appendString("sensor_version", metadataSensorSnapshot);
          appendString("metadata_site", metadataSiteSnapshot);
          appendString("metadata_zone", metadataZoneSnapshot);
          appendBool("socket_connected", socketConnectedSnapshot);
          appendString("socket_server", socketServerSnapshot);
          appendString("socket_device_id", socketDeviceIdSnapshot);

          appendBool("sensor_online", sensorOnlineSnapshot);
          appendNum("frame_fs", String(frameFsHzSnapshot, 2));
          appendNum("frame_seq", String(static_cast<unsigned long>(latestFrameSeqSnapshot)));
          appendNum("frame_end_ms", String(static_cast<unsigned long>(latestFrameEndMsSnapshot)));
          appendBool("frame_ready", latestFrameAvailableSnapshot);
          appendNum("sample_count", String(static_cast<unsigned>(FFT_SIZE)));
          appendString("capture_mode", String("interval"));
          appendNum("capture_interval_ms", String(static_cast<unsigned long>(kPeriodicCaptureIntervalMs)));
          appendBool("capture_pending", captureRequestedSnapshot);
          appendBool("capture_in_progress", captureInProgressSnapshot);
          appendBool("calibration_pending", calibrationRequestedSnapshot);
          appendBool("calibration_in_progress", calibrationInProgressSnapshot);
          appendBool("calibration_done", calibrationDoneSnapshot);

          appendString("temp_text", String(tempText));
          appendNum("temp_c", String(temperatureAvailableSnapshot ? temperatureCSnapshot : 0.0f, 2));
          appendKey("accel_g");
          json += "[";
          json += String(accelXGSnapshot, 4);
          json += ",";
          json += String(accelYGSnapshot, 4);
          json += ",";
          json += String(accelZGSnapshot, 4);
          json += "]";

          appendNum("heap_total", String(static_cast<unsigned long>(heapTotal)));
          appendNum("free_heap", String(static_cast<unsigned long>(freeHeap)));
          appendNum("largest_heap_block", String(static_cast<unsigned long>(largestBlock)));
          appendNum("flash_total", String(static_cast<unsigned long>(flashTotal)));
          appendNum("flash_used", String(static_cast<unsigned long>(flashUsed)));
          appendNum("flash_free", String(static_cast<unsigned long>(flashFree)));
          appendBool("ota_in_progress", otaInProgressSnapshot);
          appendBool("ota_has_result", otaHasResultSnapshot);
          appendBool("ota_last_success", otaLastSuccessSnapshot);
          appendBool("ota_reboot_pending", otaRebootPendingSnapshot);
          appendNum("ota_start_ms", String(static_cast<unsigned long>(otaStartMsSnapshot)));
          appendNum("ota_end_ms", String(static_cast<unsigned long>(otaEndMsSnapshot)));
          appendNum("ota_bytes_received", String(static_cast<unsigned long>(otaBytesReceivedSnapshot)));
          appendNum("ota_total_bytes", String(static_cast<unsigned long>(otaTotalBytesSnapshot)));
          appendString("ota_error", otaErrorSnapshot);

          appendBool("pkg_telemetry_enabled", dataPackagesSnapshot.telemetryEnabled);
          appendBool("pkg_connection_enabled", dataPackagesSnapshot.connectionEnabled);
          appendBool("pkg_metadata_enabled", dataPackagesSnapshot.metadataEnabled);
          appendNum("pkg_telemetry_interval_sec", String(static_cast<unsigned long>(sanitizeTelemetryIntervalMs(dataPackagesSnapshot.telemetryIntervalMs) / 1000UL)));
          appendNum("pkg_connection_interval_sec", String(static_cast<unsigned long>(sanitizeTelemetryIntervalMs(dataPackagesSnapshot.connectionIntervalMs) / 1000UL)));
          appendNum("pkg_metadata_interval_sec", String(static_cast<unsigned long>(sanitizeTelemetryIntervalMs(dataPackagesSnapshot.metadataIntervalMs) / 1000UL)));
          appendBool("pkg_vibration", dataPackagesSnapshot.includeVibration);
          appendBool("pkg_temperature", dataPackagesSnapshot.includeTemperature);
          appendBool("pkg_ax", dataPackagesSnapshot.includeAx);
          appendBool("pkg_ay", dataPackagesSnapshot.includeAy);
          appendBool("pkg_az", dataPackagesSnapshot.includeAz);
          appendBool("pkg_signal", dataPackagesSnapshot.includeSignal);
          appendBool("pkg_spectrum_x", dataPackagesSnapshot.includeSpectrumX);
          appendBool("pkg_spectrum_y", dataPackagesSnapshot.includeSpectrumY);
          appendBool("pkg_spectrum_z", dataPackagesSnapshot.includeSpectrumZ);
          appendBool("pkg_meta_firmware", dataPackagesSnapshot.includeMetaFirmware);
          appendBool("pkg_meta_sensor", dataPackagesSnapshot.includeMetaSensor);
          appendBool("pkg_meta_site", dataPackagesSnapshot.includeMetaSite);
          appendBool("pkg_meta_zone", dataPackagesSnapshot.includeMetaZone);
          appendBool("pkg_meta_uuid", dataPackagesSnapshot.includeMetaUuid);
          appendBool("pkg_meta_device_id", dataPackagesSnapshot.includeMetaDeviceId);

          json += "}";
          return json;
     }

     void appendInt16ArrayJson(String& json, const int16_t* data, size_t len, size_t step = 1) {
          if (step == 0) {
               step = 1;
          }
          json += '[';
          bool first = true;
          char numberBuf[16];
          for (size_t i = 0; i < len; i += step) {
               if (!first) {
                    json += ',';
               }
               snprintf(numberBuf, sizeof(numberBuf), "%d", static_cast<int>(data[i]));
               json += numberBuf;
               first = false;
               if ((i & 0x3Fu) == 0x3Fu) {
                    cooperativeYield();
               }
          }
          json += ']';
     }

     void streamInt16ArrayJson(const int16_t* data, size_t len, size_t step = 1) {
          if (step == 0) {
               step = 1;
          }
          char chunk[192];
          size_t used = 0;
          auto flushChunk = [&]() {
               if (used > 0) {
                    chunk[used] = '\0';
                    server.sendContent(chunk);
                    used = 0;
               }
          };
          auto appendText = [&](const char* text) {
               const size_t textLen = strlen(text);
               if (textLen >= sizeof(chunk) - 1) {
                    flushChunk();
                    server.sendContent(text);
                    return;
               }
               if (used + textLen >= sizeof(chunk) - 1) {
                    flushChunk();
               }
               memcpy(chunk + used, text, textLen);
               used += textLen;
          };

          appendText("[");
          bool first = true;
          char numberBuf[16];
          for (size_t i = 0; i < len; i += step) {
               if (!first) {
                    appendText(",");
               }
               const int count = snprintf(numberBuf, sizeof(numberBuf), "%d", static_cast<int>(data[i]));
               if (count > 0) {
                    appendText(numberBuf);
               }
               first = false;
               if ((i & 0x3Fu) == 0x3Fu) {
                    flushChunk();
                    cooperativeYield();
               }
          }
          appendText("]");
          flushChunk();
     }

     void appendUint16ArrayJson(String& json, const uint16_t* data, size_t len) {
          json += '[';
          bool first = true;
          for (size_t i = 0; i < len; ++i) {
               if (!first) {
                    json += ',';
               }
               json += String(data[i]);
               first = false;
               if ((i & 0x3Fu) == 0x3Fu) {
                    cooperativeYield();
               }
          }
          json += ']';
     }

     String buildFrameJson() {
          StateLock lock;

          if (!latestFrameAvailable) {
               return String("{\"available\":false}");
          }

          const size_t step = kFrameHttpDecimation;
          const size_t sampleCount = (FFT_SIZE + step - 1) / step;
          const float frameFsOut = frameFsHz / static_cast<float>(step);

          const float axMps2 = accelXG * kGravityMps2;
          const float ayMps2 = accelYG * kGravityMps2;
          const float azMps2 = accelZG * kGravityMps2;
          const float tempC = temperatureAvailable ? temperatureC : 0.0f;

          const size_t valuesPerAxis = sampleCount;
          const size_t estimatedBytes = 256 + (valuesPerAxis * 8 * 3);
          String json;
          if (!json.reserve(estimatedBytes)) {
               logPrintf(
                   "[HTTP] /api/frame skipped: reserve_failed (need=%u, freeHeap=%lu)\n",
                   static_cast<unsigned>(estimatedBytes),
                   static_cast<unsigned long>(ESP.getFreeHeap()));
               return String("{\"available\":false,\"error\":\"frame_memory\"}");
          }
          json += "{\"available\":true";
          json += ",\"sample_count\":";
          json += String(static_cast<unsigned>(sampleCount));
          json += ",\"sample_rate_hz\":";
          json += String(frameFsOut, 2);
          json += ",\"lsb_per_g\":256.0";
          json += ",\"ax\":";
          json += String(axMps2, 2);
          json += ",\"ay\":";
          json += String(ayMps2, 2);
          json += ",\"az\":";
          json += String(azMps2, 2);
          json += ",\"temperature\":";
          json += String(tempC, 2);
          json += ",\"x_raw\":";
          appendInt16ArrayJson(json, frameXBuf, FFT_SIZE, step);
          json += ",\"y_raw\":";
          appendInt16ArrayJson(json, frameYBuf, FFT_SIZE, step);
          json += ",\"z_raw\":";
          appendInt16ArrayJson(json, frameZBuf, FFT_SIZE, step);
          json += '}';
          return json;
     }

     String buildSocketTelemetryJson(const DataPackagesConfig& config,
                                     const String& deviceId,
                                     const String& telemetryUuid) {
          StateLock lock;

          if (!latestFrameAvailable) {
               return String("{\"available\":false}");
          }

          const size_t step = kFrameHttpDecimation;
          const size_t sampleCount = (FFT_SIZE + step - 1) / step;
          const float frameFsOut = frameFsHz / static_cast<float>(step);
          const float axMps2 = accelXG * kGravityMps2;
          const float ayMps2 = accelYG * kGravityMps2;
          const float azMps2 = accelZG * kGravityMps2;
          const float tempC = temperatureAvailable ? temperatureC : 0.0f;
          const float accelRmsMps2 = sqrtf(axMps2 * axMps2 + ayMps2 * ayMps2 + azMps2 * azMps2);
          const float vxRmsMms = velocityXRmsMms;
          const float vyRmsMms = velocityYRmsMms;
          const float vzRmsMms = velocityZRmsMms;
          const float velocityMms = velocityRmsMms;
          const float velocityEffectiveMaxHz = velocityRmsEffectiveBandMaxHz;
          const bool velocityBandLimited = velocityRmsBandLimited;
          float meanXRaw = 0.0f;
          float meanYRaw = 0.0f;
          float meanZRaw = 0.0f;
          for (size_t i = 0; i < FFT_SIZE; ++i) {
               meanXRaw += static_cast<float>(frameXBuf[i]);
               meanYRaw += static_cast<float>(frameYBuf[i]);
               meanZRaw += static_cast<float>(frameZBuf[i]);
          }
          meanXRaw /= static_cast<float>(FFT_SIZE);
          meanYRaw /= static_cast<float>(FFT_SIZE);
          meanZRaw /= static_cast<float>(FFT_SIZE);
          const float drmsXUm = computeDisplacementRmsUmFromSamples(frameXBuf, FFT_SIZE, meanXRaw, kAdxlGainX, frameFsHz);
          const float drmsYUm = computeDisplacementRmsUmFromSamples(frameYBuf, FFT_SIZE, meanYRaw, kAdxlGainY, frameFsHz);
          const float drmsZUm = computeDisplacementRmsUmFromSamples(frameZBuf, FFT_SIZE, meanZRaw, kAdxlGainZ, frameFsHz);

          String json;
          if (!json.reserve(1280)) {
               return String();
          }
          json += "{\"deviceId\":\"";
          json += jsonEscape(deviceId);
          json += "\",\"uuid\":\"";
          json += String(deviceUuidText);
          json += "\",\"telemetryUuid\":\"";
          json += jsonEscape(telemetryUuid);
          json += "\",\"telemetry_uuid\":\"";
          json += jsonEscape(telemetryUuid);
          json += "\"";
          json += ",\"available\":true";
          json += ",\"firmware_version\":\"";
          json += jsonEscape(String(kVersionFirmware));
          json += "\"";
          json += ",\"sample_count\":";
          json += String(static_cast<unsigned>(sampleCount));
          json += ",\"sample_rate_hz\":";
          json += String(frameFsOut, 2);
          json += ",\"actual_sample_rate_hz\":";
          json += String(frameFsHz, 2);
          json += ",\"range_g\":";
          json += String((RANGE_BITS == 0x03) ? 16 : 8);
          json += ",\"lsb_per_g\":";
          json += String(kLsbPerG, 1);
          json += ",\"scale_mps2_per_lsb\":";
          json += String(kGravityMps2 / kLsbPerG, 6);
          json += ",\"dropped_samples\":";
          json += String(static_cast<unsigned long>(droppedSamples));
          json += ",\"dropped_samples_estimated\":";
          json += droppedSamplesEstimated ? "true" : "false";
          json += ",\"fifo_overrun_count\":";
          json += String(static_cast<unsigned long>(fifoOverrunCount));
          json += ",\"capture_timeout_count\":";
          json += String(static_cast<unsigned long>(captureTimeoutCount));
          json += ",\"i2c_read_error_count\":";
          json += String(static_cast<unsigned long>(i2cReadErrorCount));
          json += ",\"accel_unit\":\"m/s2 RMS\"";

          auto appendNum = [&](const char* key, const String& value) {
               json += ",\"";
               json += key;
               json += "\":";
               json += value;
          };

          if (config.includeVibration) {
               appendNum("vibration", String(velocityMms, 2));
               json += ",\"vibration_unit\":\"mm/s RMS\"";
          }
          appendNum("velocity_rms_mms", String(velocityMms, 2));
          appendNum("vx_rms_mms", String(vxRmsMms, 2));
          appendNum("vy_rms_mms", String(vyRmsMms, 2));
          appendNum("vz_rms_mms", String(vzRmsMms, 2));
          appendNum("velocity_rms_band_min_hz", String(kVelocityRmsBandMinHz, 1));
          appendNum("velocity_rms_band_max_hz", String(kVelocityRmsBandMaxHz, 1));
          appendNum("velocity_rms_effective_band_max_hz", String(velocityEffectiveMaxHz, 1));
          json += ",\"velocity_rms_band_limited\":";
          json += velocityBandLimited ? "true" : "false";
          json += ",\"velocity_rms_method\":\"max_axis\"";
          if (config.includeTemperature) {
               appendNum("temperature", String(tempC, 2));
          }
          if (config.includeAx) {
               appendNum("ax", String(axMps2, 2));
          }
          if (config.includeAy) {
               appendNum("ay", String(ayMps2, 2));
          }
          if (config.includeAz) {
               appendNum("az", String(azMps2, 2));
          }
          appendNum("ax_rms_mps2", String(axMps2, 2));
          appendNum("ay_rms_mps2", String(ayMps2, 2));
          appendNum("az_rms_mps2", String(azMps2, 2));
          appendNum("accel_rms_mps2", String(accelRmsMps2, 2));
          appendNum("drms_x_um", String(drmsXUm, 2));
          appendNum("drms_y_um", String(drmsYUm, 2));
          appendNum("drms_z_um", String(drmsZUm, 2));
          appendNum("drms_band_min_hz", String(kDisplacementRmsBandMinHz, 1));
          appendNum("drms_band_max_hz", String(kDisplacementRmsBandMaxHz, 1));
          json += ",\"drms_unit\":\"um_rms\"";
          if (config.includeSignal) {
               const int signal = WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : -127;
               appendNum("signal", String(signal));
          }
          json += '}';
          return json;
     }

     String requestRemoteIpText() {
          return server.client().remoteIP().toString();
     }

     uint32_t parseUintArgOrZero(const String& raw) {
          String value = raw;
          value.trim();
          if (value.isEmpty()) {
               return 0;
          }
          for (size_t i = 0; i < value.length(); ++i) {
               if (!isDigit(static_cast<unsigned char>(value[i]))) {
                    return 0;
               }
          }
          return static_cast<uint32_t>(value.toInt());
     }

     String buildTerminalLogsJson(uint32_t sinceSeq) {
          uint32_t latestSnapshot = 0;
          uint32_t oldestSnapshot = 0;
          uint32_t startSeq = 0;
          uint32_t droppedBytes = 0;
          bool overflow = false;
          bool more = false;
          char chunk[kTerminalLogApiChunkBytes + 1] = {0};
          size_t chunkLen = 0;
          uint32_t cursor = 0;
          {
               StateLock lock;
               latestSnapshot = terminalLogTotalBytes;
               const uint32_t availableBytes = static_cast<uint32_t>(terminalLogUsed);
               oldestSnapshot = (availableBytes <= latestSnapshot) ? (latestSnapshot - availableBytes) : 0;
               overflow = sinceSeq < oldestSnapshot;
               if (overflow) {
                    droppedBytes = oldestSnapshot - sinceSeq;
               }
               startSeq = overflow ? oldestSnapshot : sinceSeq;
               if (startSeq > latestSnapshot) {
                    startSeq = latestSnapshot;
               }

               const uint32_t pendingBytes = latestSnapshot - startSeq;
               const size_t adaptiveChunkLimit =
                   ESP.getFreeHeap() < 20000UL
                       ? (kTerminalLogApiChunkBytes / 2)
                       : kTerminalLogApiChunkBytes;
               chunkLen = static_cast<size_t>(
                   pendingBytes > adaptiveChunkLimit
                       ? adaptiveChunkLimit
                       : pendingBytes);
               more = pendingBytes > static_cast<uint32_t>(chunkLen);
               cursor = startSeq + static_cast<uint32_t>(chunkLen);

               if (chunkLen > 0 && terminalLogUsed > 0) {
                    const size_t oldestPos = (terminalLogWritePos + kTerminalLogCapacity - terminalLogUsed) % kTerminalLogCapacity;
                    const uint32_t relativeStart = startSeq - oldestSnapshot;
                    size_t readPos = (oldestPos + static_cast<size_t>(relativeStart)) % kTerminalLogCapacity;
                    for (size_t i = 0; i < chunkLen; ++i) {
                         chunk[i] = terminalLogBuffer[readPos];
                         readPos = (readPos + 1) % kTerminalLogCapacity;
                    }
                    chunk[chunkLen] = '\0';
               }
          }

          const bool changed = cursor != sinceSeq || overflow;
          String json;
          json.reserve((chunkLen * 2) + 192);
          json += "{\"ok\":true,\"cursor\":";
          json += String(static_cast<unsigned long>(cursor));
          json += ",\"latest\":";
          json += String(static_cast<unsigned long>(latestSnapshot));
          json += ",\"overflow\":";
          json += overflow ? "true" : "false";
          json += ",\"dropped\":";
          json += String(static_cast<unsigned long>(droppedBytes));
          json += ",\"more\":";
          json += more ? "true" : "false";
          json += ",\"changed\":";
          json += changed ? "true" : "false";
          json += ",\"chunk\":\"";
          if (changed) {
               for (size_t i = 0; i < chunkLen; ++i) {
                    const char c = chunk[i];
                    if (c == '\\') {
                         json += "\\\\";
                    } else if (c == '"') {
                         json += "\\\"";
                    } else if (c == '\r') {
                         continue;
                    } else if (c == '\n') {
                         json += "\\n";
                    } else if (static_cast<unsigned char>(c) < 0x20u) {
                         json += ' ';
                    } else {
                         json += c;
                    }
               }
          }
          json += "\"}";
          return json;
     }

     void handleTerminalLogs() {
          if (!kEnableWebTerminal) {
               server.send(
                   200,
                   "application/json",
                   "{\"ok\":true,\"disabled\":true,\"cursor\":0,\"latest\":0,\"overflow\":false,\"dropped\":0,\"more\":false,\"changed\":false,\"chunk\":\"\"}");
               return;
          }
          const uint32_t sinceSeq = server.hasArg("since")
                                        ? parseUintArgOrZero(server.arg("since"))
                                        : 0;
          server.send(200, "application/json", buildTerminalLogsJson(sinceSeq));
     }

     void sendFrameJsonResponse() {
          StateLock lock;

          if (!latestFrameAvailable) {
               server.send(200, "application/json", "{\"available\":false}");
               return;
          }

          const size_t step = kFrameHttpDecimation;
          const size_t sampleCount = (FFT_SIZE + step - 1) / step;
          const float frameFsOut = frameFsHz / static_cast<float>(step);
          const float axMps2 = accelXG * kGravityMps2;
          const float ayMps2 = accelYG * kGravityMps2;
          const float azMps2 = accelZG * kGravityMps2;
          const float tempC = temperatureAvailable ? temperatureC : 0.0f;
          char numberBuf[24];
          auto sendUInt = [&](unsigned long value) {
               snprintf(numberBuf, sizeof(numberBuf), "%lu", value);
               server.sendContent(numberBuf);
          };
          auto sendFloat = [&](float value, uint8_t decimals) {
               snprintf(numberBuf, sizeof(numberBuf), "%.*f", static_cast<int>(decimals), static_cast<double>(value));
               server.sendContent(numberBuf);
          };

          server.setContentLength(CONTENT_LENGTH_UNKNOWN);
          server.send(200, "application/json", "");
          server.sendContent("{\"available\":true");
          server.sendContent(",\"sample_count\":");
          sendUInt(static_cast<unsigned long>(sampleCount));
          server.sendContent(",\"sample_rate_hz\":");
          sendFloat(frameFsOut, 2);
          server.sendContent(",\"lsb_per_g\":256.0");
          server.sendContent(",\"ax\":");
          sendFloat(axMps2, 2);
          server.sendContent(",\"ay\":");
          sendFloat(ayMps2, 2);
          server.sendContent(",\"az\":");
          sendFloat(azMps2, 2);
          server.sendContent(",\"temperature\":");
          sendFloat(tempC, 2);
          server.sendContent(",\"x_raw\":");
          streamInt16ArrayJson(frameXBuf, FFT_SIZE, step);
          server.sendContent(",\"y_raw\":");
          streamInt16ArrayJson(frameYBuf, FFT_SIZE, step);
          server.sendContent(",\"z_raw\":");
          streamInt16ArrayJson(frameZBuf, FFT_SIZE, step);
          server.sendContent("}");
          // Final empty chunk terminates chunked transfer for ESP8266WebServer.
          server.sendContent("");
     }

     void handleRoot() {
          markHttpActivity();
          server.send_P(200, "text/html", reinterpret_cast<PGM_P>(kWebPage));
     }

     void handleStatus() {
          markHttpActivity();
          if (kEnableHttpLogs) {
               logPrintf("[HTTP] %s GET /api/status\n", requestRemoteIpText().c_str());
          }
          server.send(200, "application/json", buildStatusJson());
          if (kEnableHttpLogs) {
               logPrintln("[HTTP] /api/status response sent");
          }
     }

     void handleFrame() {
          markHttpActivity();
          if (kEnableHttpLogs) {
               logPrintf("[HTTP] %s GET /api/frame\n", requestRemoteIpText().c_str());
          }
          sendFrameJsonResponse();
          if (kEnableHttpLogs) {
               logPrintln("[HTTP] /api/frame response sent");
          }
     }

     void handleCapture() {
          if (kEnableHttpLogs) {
               logPrintf("[HTTP] %s POST /api/capture\n", requestRemoteIpText().c_str());
          }
          bool ready = false;
          uint32_t latestFrameSeqSnapshot = 0;
          bool latestFrameReadySnapshot = false;

          {
               StateLock lock;
               ready = samplingStarted && sensorOnline;
               latestFrameSeqSnapshot = latestFrameSeq;
               latestFrameReadySnapshot = latestFrameAvailable;
          }

          if (!ready) {
               server.send(409, "application/json", "{\"ok\":false,\"error\":\"sensor not ready\"}");
               if (kEnableHttpLogs) {
                    logPrintln("[HTTP] /api/capture rejected: sensor not ready");
               }
               return;
          }

          char response[192];
          snprintf(
              response,
              sizeof(response),
              "{\"ok\":true,\"queued\":false,\"state\":\"interval_mode\",\"frame_ready\":%s,\"frame_seq\":%lu,\"capture_interval_ms\":%lu}",
              latestFrameReadySnapshot ? "true" : "false",
              static_cast<unsigned long>(latestFrameSeqSnapshot),
              static_cast<unsigned long>(kPeriodicCaptureIntervalMs));
          server.send(200, "application/json", response);
          if (kEnableHttpLogs) {
               logPrintln("[HTTP] /api/capture response: interval mode (no manual queue)");
          }
     }

     void handleCalibrate() {
          if (kEnableHttpLogs) {
               logPrintf("[HTTP] %s POST /api/calibrate\n", requestRemoteIpText().c_str());
          }
          bool ready = false;
          bool calibrationPendingSnapshot = false;
          bool calibrationRunningSnapshot = false;
          bool captureRunningSnapshot = false;

          {
               StateLock lock;
               ready = samplingStarted && sensorOnline;
               calibrationPendingSnapshot = calibrationRequested;
               calibrationRunningSnapshot = calibrationInProgress;
               captureRunningSnapshot = captureInProgress;

               if (ready && !calibrationPendingSnapshot && !calibrationRunningSnapshot) {
                    calibrationRequested = true;
                    calibrationRequestedByAuto = false;
                    calibrationDone = false;
                    captureRequested = false;
                    calibrationPendingSnapshot = true;
               }
          }

          if (!ready) {
               server.send(409, "application/json", "{\"ok\":false,\"error\":\"sensor not ready\"}");
               if (kEnableHttpLogs) {
                    logPrintln("[HTTP] /api/calibrate rejected: sensor not ready");
               }
               return;
          }

          if (calibrationRunningSnapshot) {
               server.send(202, "application/json", "{\"ok\":true,\"queued\":false,\"state\":\"calibrating\"}");
               if (kEnableHttpLogs) {
                    logPrintln("[HTTP] /api/calibrate response: already calibrating");
               }
               return;
          }

          if (calibrationPendingSnapshot) {
               if (captureRunningSnapshot) {
                    server.send(202, "application/json", "{\"ok\":true,\"queued\":true,\"state\":\"queued_after_capture\"}");
                    if (kEnableHttpLogs) {
                         logPrintln("[HTTP] /api/calibrate response: queued after capture");
                    }
                    return;
               }
               server.send(202, "application/json", "{\"ok\":true,\"queued\":true,\"state\":\"queued\"}");
               if (kEnableHttpLogs) {
                    logPrintln("[HTTP] /api/calibrate response: already queued");
               }
               return;
          }

          server.send(202, "application/json", "{\"ok\":true,\"queued\":true,\"state\":\"queued\"}");
          if (kEnableHttpLogs) {
               logPrintln("[HTTP] /api/calibrate response: calibration queued");
          }
     }

     void handleStaConfig() {
          if (!server.hasArg("ssid")) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"missing ssid\"}");
               return;
          }

          const String newSsid = server.arg("ssid");
          const String newPassword = server.hasArg("password") ? server.arg("password") : "";

          {
               StateLock lock;
               staSsid = newSsid;
               staPassword = newPassword;
               staConnectRequested = false;
               staTimeoutNotified = false;
               staConnectedLogged = false;
               staDisconnectedLogged = false;
          }

          saveStaCredentials(newSsid, newPassword);
          WiFi.disconnect(false);
          connectStaIfConfigured(true);

          server.send(200, "application/json", "{\"ok\":true,\"message\":\"saved\"}");
     }

     void handleSocketConfig() {
          if (!kEnableSocketIo) {
               server.send(410, "application/json", "{\"ok\":false,\"error\":\"socket_io_disabled\"}");
               return;
          }
          const String newServer = server.hasArg("server") ? server.arg("server") : "";
          const String newToken = server.hasArg("token") ? server.arg("token") : "";
          const String trimmedServer = String(newServer);
          String normalizedServer = trimmedServer;
          normalizedServer.trim();

          if (!normalizedServer.isEmpty()) {
               SocketEndpoint endpoint;
               if (!parseSocketServerUrl(normalizedServer, endpoint)) {
                    server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_socket_server_url\"}");
                    return;
               }
          }

          String currentServer;
          String currentToken;
          {
               StateLock lock;
               currentServer = socketServerUrl;
               currentToken = socketToken;
          }
          if (normalizedServer == currentServer && newToken == currentToken) {
               server.send(200, "application/json", "{\"ok\":true,\"message\":\"saved\"}");
               return;
          }

          String ssidSnapshot;
          String passwordSnapshot;
          {
               StateLock lock;
               socketServerUrl = normalizedServer;
               socketToken = newToken;
               ssidSnapshot = staSsid;
               passwordSnapshot = staPassword;
          }

          saveStaCredentials(ssidSnapshot, passwordSnapshot);
          applySocketConfig(true);
          server.send(200, "application/json", "{\"ok\":true,\"message\":\"saved\"}");
     }

     bool parseBooleanArgValue(const String& raw) {
          if (raw == "1") {
               return true;
          }
          String value = raw;
          value.toLowerCase();
          return value == "true" || value == "on" || value == "yes";
     }

     bool parseIntervalSecArg(const String& raw, uint32_t& intervalSec) {
          String value = raw;
          value.trim();
          if (value.isEmpty()) {
               return false;
          }
          for (size_t i = 0; i < value.length(); ++i) {
               if (!isDigit(static_cast<unsigned char>(value[i]))) {
                    return false;
               }
          }
          const unsigned long parsed = value.toInt();
          if (parsed == 0 || parsed > (kMaxSocketTelemetryIntervalMs / 1000UL)) {
               return false;
          }
          intervalSec = static_cast<uint32_t>(parsed);
          return true;
     }

     void setOtaErrorText(const char* message) {
          strncpy(otaLastError, message, sizeof(otaLastError) - 1);
          otaLastError[sizeof(otaLastError) - 1] = '\0';
     }

     String buildOtaStatusJson() {
          bool inProgressSnapshot = false;
          bool hasResultSnapshot = false;
          bool lastSuccessSnapshot = false;
          bool rebootPendingSnapshot = false;
          uint32_t startMsSnapshot = 0;
          uint32_t endMsSnapshot = 0;
          uint32_t rebootAtMsSnapshot = 0;
          uint32_t bytesReceivedSnapshot = 0;
          uint32_t totalBytesSnapshot = 0;
          String errorSnapshot;
          {
               StateLock lock;
               inProgressSnapshot = otaInProgress;
               hasResultSnapshot = otaHasResult;
               lastSuccessSnapshot = otaLastSuccess;
               rebootPendingSnapshot = otaRebootPending;
               startMsSnapshot = otaStartMs;
               endMsSnapshot = otaEndMs;
               rebootAtMsSnapshot = otaRebootAtMs;
               bytesReceivedSnapshot = otaBytesReceived;
               totalBytesSnapshot = otaTotalBytes;
               errorSnapshot = String(otaLastError);
          }

          String json;
          json.reserve(320);
          json += "{";
          json += "\"in_progress\":";
          json += inProgressSnapshot ? "true" : "false";
          json += ",\"has_result\":";
          json += hasResultSnapshot ? "true" : "false";
          json += ",\"last_success\":";
          json += lastSuccessSnapshot ? "true" : "false";
          json += ",\"reboot_pending\":";
          json += rebootPendingSnapshot ? "true" : "false";
          json += ",\"start_ms\":";
          json += String(static_cast<unsigned long>(startMsSnapshot));
          json += ",\"end_ms\":";
          json += String(static_cast<unsigned long>(endMsSnapshot));
          json += ",\"reboot_at_ms\":";
          json += String(static_cast<unsigned long>(rebootAtMsSnapshot));
          json += ",\"bytes_received\":";
          json += String(static_cast<unsigned long>(bytesReceivedSnapshot));
          json += ",\"total_bytes\":";
          json += String(static_cast<unsigned long>(totalBytesSnapshot));
          json += ",\"error\":\"";
          json += jsonEscape(errorSnapshot);
          json += "\"";
          json += "}";
          return json;
     }

     void handleOtaStatus() {
          server.send(200, "application/json", buildOtaStatusJson());
     }

     void handleOtaUpload() {
          bool inProgressSnapshot = false;
          bool hasResultSnapshot = false;
          bool lastSuccessSnapshot = false;
          bool rebootPendingSnapshot = false;
          String errorSnapshot;
          {
               StateLock lock;
               inProgressSnapshot = otaInProgress;
               hasResultSnapshot = otaHasResult;
               lastSuccessSnapshot = otaLastSuccess;
               rebootPendingSnapshot = otaRebootPending;
               errorSnapshot = String(otaLastError);
          }

          if (inProgressSnapshot) {
               server.send(202, "application/json", "{\"ok\":true,\"state\":\"uploading\"}");
               return;
          }
          if (!hasResultSnapshot) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"no_firmware_received\"}");
               return;
          }
          if (!lastSuccessSnapshot) {
               String response = "{\"ok\":false,\"error\":\"";
               response += jsonEscape(errorSnapshot.isEmpty() ? String("ota_failed") : errorSnapshot);
               response += "\"}";
               server.send(500, "application/json", response);
               return;
          }
          server.send(
              200,
              "application/json",
              rebootPendingSnapshot
                  ? "{\"ok\":true,\"message\":\"firmware_updated\",\"reboot_pending\":true}"
                  : "{\"ok\":true,\"message\":\"firmware_updated\",\"reboot_pending\":false}");
     }

     void handleOtaUploadChunk() {
          HTTPUpload& upload = server.upload();

          if (upload.status == UPLOAD_FILE_START) {
               const uint32_t now = millis();
               {
                    StateLock lock;
                    otaInProgress = true;
                    otaHasResult = false;
                    otaLastSuccess = false;
                    otaRebootPending = false;
                    otaStartMs = now;
                    otaEndMs = 0;
                    otaRebootAtMs = 0;
                    otaBytesReceived = 0;
                    otaTotalBytes = static_cast<uint32_t>(upload.totalSize);
                    otaLastError[0] = '\0';
                    socketCommandAckPending = false;
                    socketPendingCommandId[0] = '\0';
                    captureRequested = false;
                    calibrationRequested = false;
               }
               if (kEnableSocketIo) {
                    socketIO.disconnect();
               }

               const uint32_t maxSketchSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
               if (!Update.begin(maxSketchSpace)) {
                    StateLock lock;
                    setOtaErrorText("update_begin_failed");
                    otaInProgress = false;
                    otaHasResult = true;
                    otaLastSuccess = false;
                    otaEndMs = millis();
                    otaRebootPending = false;
                    otaRebootAtMs = 0;
               } else {
                    logPrintf(
                        "[OTA] Upload started: %s (declared=%u bytes)\n",
                        upload.filename.c_str(),
                        static_cast<unsigned>(upload.totalSize));
               }
               return;
          }

          if (upload.status == UPLOAD_FILE_WRITE) {
               bool canWrite = false;
               {
                    StateLock lock;
                    canWrite = otaInProgress;
               }
               if (!canWrite) {
                    return;
               }
               const size_t written = Update.write(upload.buf, upload.currentSize);
               if (written != upload.currentSize) {
                    StateLock lock;
                    setOtaErrorText("update_write_failed");
                    otaInProgress = false;
                    otaHasResult = true;
                    otaLastSuccess = false;
                    otaEndMs = millis();
                    otaRebootPending = false;
                    otaRebootAtMs = 0;
                    return;
               }
               {
                    StateLock lock;
                    otaBytesReceived += static_cast<uint32_t>(written);
               }
               return;
          }

          if (upload.status == UPLOAD_FILE_END) {
               bool wasInProgress = false;
               {
                    StateLock lock;
                    wasInProgress = otaInProgress;
               }
               if (!wasInProgress) {
                    return;
               }
               const bool updateOk = Update.end(true);
               {
                    StateLock lock;
                    otaInProgress = false;
                    otaHasResult = true;
                    otaLastSuccess = updateOk;
                    otaEndMs = millis();
                    if (updateOk) {
                         otaBytesReceived = static_cast<uint32_t>(upload.totalSize);
                         otaTotalBytes = static_cast<uint32_t>(upload.totalSize);
                         otaRebootPending = true;
                         otaRebootAtMs = otaEndMs + kOtaRebootDelayMs;
                         otaLastError[0] = '\0';
                    } else {
                         setOtaErrorText("update_finalize_failed");
                         otaRebootPending = false;
                         otaRebootAtMs = 0;
                    }
               }
               if (updateOk) {
                    logPrintf("[OTA] Upload finished: %u bytes. Reboot scheduled.\n", static_cast<unsigned>(upload.totalSize));
               }
               return;
          }

          if (upload.status == UPLOAD_FILE_ABORTED) {
               Update.end(false);
               StateLock lock;
               otaInProgress = false;
               otaHasResult = true;
               otaLastSuccess = false;
               otaEndMs = millis();
               otaRebootPending = false;
               otaRebootAtMs = 0;
               setOtaErrorText("upload_aborted");
               logPrintln("[OTA] Upload aborted.");
               return;
          }
     }

     void handleDataPackagesConfig() {
          if (!server.hasArg("telemetry_interval_sec") || !server.hasArg("connection_interval_sec") ||
              !server.hasArg("metadata_interval_sec")) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"missing_interval_fields\"}");
               return;
          }

          uint32_t telemetryIntervalSec = 0;
          uint32_t connectionIntervalSec = 0;
          uint32_t metadataIntervalSec = 0;
          if (!parseIntervalSecArg(server.arg("telemetry_interval_sec"), telemetryIntervalSec)) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_telemetry_interval_sec\"}");
               return;
          }
          if (!parseIntervalSecArg(server.arg("connection_interval_sec"), connectionIntervalSec)) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_connection_interval_sec\"}");
               return;
          }
          if (!parseIntervalSecArg(server.arg("metadata_interval_sec"), metadataIntervalSec)) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_metadata_interval_sec\"}");
               return;
          }

          DataPackagesConfig requested;
          requested.telemetryEnabled = parseBooleanArgValue(server.arg("telemetry_enabled"));
          requested.connectionEnabled = parseBooleanArgValue(server.arg("connection_enabled"));
          requested.metadataEnabled = parseBooleanArgValue(server.arg("metadata_enabled"));
          requested.includeVibration = parseBooleanArgValue(server.arg("vibration"));
          requested.includeTemperature = parseBooleanArgValue(server.arg("temperature"));
          requested.includeAx = parseBooleanArgValue(server.arg("ax"));
          requested.includeAy = parseBooleanArgValue(server.arg("ay"));
          requested.includeAz = parseBooleanArgValue(server.arg("az"));
          requested.includeSignal = parseBooleanArgValue(server.arg("signal"));
          requested.includeSpectrumX = parseBooleanArgValue(server.arg("spectrum_x"));
          requested.includeSpectrumY = parseBooleanArgValue(server.arg("spectrum_y"));
          requested.includeSpectrumZ = parseBooleanArgValue(server.arg("spectrum_z"));
          requested.includeMetaFirmware = parseBooleanArgValue(server.arg("meta_firmware"));
          requested.includeMetaSensor = parseBooleanArgValue(server.arg("meta_sensor"));
          requested.includeMetaSite = parseBooleanArgValue(server.arg("meta_site"));
          requested.includeMetaZone = parseBooleanArgValue(server.arg("meta_zone"));
          requested.includeMetaUuid = parseBooleanArgValue(server.arg("meta_uuid"));
          requested.includeMetaDeviceId = parseBooleanArgValue(server.arg("meta_device_id"));
          String requestedMetadataFirmware;
          String requestedMetadataSensor;
          String requestedMetadataSite;
          String requestedMetadataZone;
          {
               StateLock lock;
               requestedMetadataFirmware = metadataFirmwareName;
               requestedMetadataSensor = metadataSensorVersion;
               requestedMetadataSite = metadataSite;
               requestedMetadataZone = metadataZone;
          }
          if (server.hasArg("metadata_firmware_value")) {
               requestedMetadataFirmware = sanitizeMetadataValue(
                   server.arg("metadata_firmware_value"),
                   requestedMetadataFirmware);
          }
          if (server.hasArg("metadata_sensor_value")) {
               requestedMetadataSensor = sanitizeMetadataValue(
                   server.arg("metadata_sensor_value"),
                   requestedMetadataSensor);
          }
          if (server.hasArg("metadata_site_value")) {
               requestedMetadataSite = sanitizeMetadataValue(
                   server.arg("metadata_site_value"),
                   requestedMetadataSite);
          }
          if (server.hasArg("metadata_zone_value")) {
               requestedMetadataZone = sanitizeMetadataValue(
                   server.arg("metadata_zone_value"),
                   requestedMetadataZone);
          }
          requestedMetadataFirmware = sanitizeMetadataValue(
              resolveDefaultDeviceId(),
              requestedMetadataFirmware);

          if (!requested.telemetryEnabled && !requested.connectionEnabled && !requested.metadataEnabled) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"at_least_one_package_enabled\"}");
               return;
          }
          if (requested.telemetryEnabled && !hasAnyTelemetryField(requested)) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"telemetry_field_required\"}");
               return;
          }
          if (requested.metadataEnabled && !hasAnyMetadataField(requested)) {
               server.send(400, "application/json", "{\"ok\":false,\"error\":\"metadata_field_required\"}");
               return;
          }
          requested.telemetryIntervalMs = sanitizeTelemetryIntervalMs(telemetryIntervalSec * 1000UL);
          requested.connectionIntervalMs = sanitizeTelemetryIntervalMs(connectionIntervalSec * 1000UL);
          requested.metadataIntervalMs = sanitizeTelemetryIntervalMs(metadataIntervalSec * 1000UL);

          String ssidSnapshot;
          String passwordSnapshot;
          {
               StateLock lock;
               dataPackagesConfig = requested;
               resetSocketSpectrumTransfer();
               lastSocketHeartbeatMs = 0;
               lastSocketTelemetryMs = 0;
               lastSocketMetadataMs = 0;
               ssidSnapshot = staSsid;
               passwordSnapshot = staPassword;
               metadataFirmwareName = requestedMetadataFirmware;
               metadataSensorVersion = requestedMetadataSensor;
               metadataSite = requestedMetadataSite;
               metadataZone = requestedMetadataZone;
          }

          saveStaCredentials(ssidSnapshot, passwordSnapshot);
          server.send(200, "application/json", "{\"ok\":true,\"message\":\"saved\"}");
     }

     void setupWebServer() {
          server.on("/", HTTP_GET, handleRoot);
          server.on("/api/status", HTTP_GET, handleStatus);
          server.on("/api/logs", HTTP_GET, handleTerminalLogs);
          server.on("/api/ota/status", HTTP_GET, handleOtaStatus);
          server.on("/api/ota/upload", HTTP_POST, handleOtaUpload, handleOtaUploadChunk);
          server.on("/api/frame", HTTP_GET, handleFrame);
          server.on("/api/capture", HTTP_POST, handleCapture);
          server.on("/api/calibrate", HTTP_POST, handleCalibrate);
          server.on("/api/sta", HTTP_POST, handleStaConfig);
          server.on("/api/socket", HTTP_POST, handleSocketConfig);
          server.on("/api/data-packages", HTTP_POST, handleDataPackagesConfig);
          server.begin();
     }

     void setupWifiApSta() {
         WiFi.mode(kEnableSoftApFallback ? WIFI_AP_STA : WIFI_STA);
         WiFi.setAutoConnect(false);
         WiFi.setAutoReconnect(false);
         WiFi.setSleepMode(WIFI_NONE_SLEEP);

         if (kEnableSoftApFallback) {
               apSsid = buildApSsid();
               if (!WiFi.softAPConfig(kApIp, kApGateway, kApSubnet)) {
                    if (kEnableWifiLogs) {
                         logPrintln("[WiFi] Failed to configure AP IP");
                    }
               }

               const bool apOk = WiFi.softAP(apSsid.c_str(), kApPassword);
               if (!apOk) {
                    if (kEnableWifiLogs) {
                         logPrintln("[WiFi] Failed to start AP");
                    }
               }
         }

          loadStaCredentials();
          connectStaIfConfigured(true);
     }
