     bool isPrintableAscii(char c) {
          return c >= 32 && c <= 126;
     }

     bool isValidWifiField(const char* buf, size_t maxLen, bool allowEmpty) {
          bool hasContent = false;
          for (size_t i = 0; i < maxLen; ++i) {
               const char c = buf[i];
               if (c == '\0') {
                    return allowEmpty || hasContent;
               }
               if (!isPrintableAscii(c)) {
                    return false;
               }
               hasContent = true;
          }
          return false;
     }

     String sanitizeMetadataValue(const String& raw, const String& fallback) {
          String trimmed = raw;
          trimmed.trim();
          if (trimmed.isEmpty()) {
               return fallback;
          }

          String sanitized;
          sanitized.reserve(kMetadataFieldMaxLen);
          for (size_t i = 0; i < trimmed.length(); ++i) {
               const char c = trimmed[i];
               if (!isPrintableAscii(c)) {
                    continue;
               }
               sanitized += c;
               if (sanitized.length() >= kMetadataFieldMaxLen) {
                    break;
               }
          }
          sanitized.trim();
          if (sanitized.isEmpty()) {
               return fallback;
          }
          return sanitized;
     }

     void saveStaCredentials(const String& ssid, const String& password);

     void setupTemperatureSensor() {
          tempSensors.begin();
          tempSensorPresent = tempSensors.getDeviceCount() > 0;
          if (!tempSensorPresent) {
               if (ENABLE_TEMP_LOG) {
                    logPrintln("[TEMP] DS18B20 not found.");
               }
               return;
          }
          tempSensors.setWaitForConversion(false);
          tempSensors.requestTemperatures();
          tempConversionStartMs = millis();
          tempConversionInProgress = true;
          if (ENABLE_TEMP_LOG) {
               logPrintf("[TEMP] DS18B20 detected (%u device).\n", static_cast<unsigned>(tempSensors.getDeviceCount()));
          }
     }

     void updateTemperatureSensor() {
          if (!tempSensorPresent) {
               return;
          }

          const uint32_t now = millis();
          if (!tempConversionInProgress) {
               tempSensors.requestTemperatures();
               tempConversionStartMs = now;
               tempConversionInProgress = true;
               return;
          }

          if (now - tempConversionStartMs < 750) {
               return;
          }

          const float t = tempSensors.getTempCByIndex(0);
          tempConversionInProgress = false;

          if (t == DEVICE_DISCONNECTED_C || t < -100.0f || t > 150.0f) {
               if (ENABLE_TEMP_LOG) {
                    logPrintln("[TEMP] Read failed.");
               }
               return;
          }

          {
               StateLock lock;
               temperatureC = t;
               temperatureAvailable = true;
          }
          if (ENABLE_TEMP_LOG) {
               logPrintf("Temperature: %.2f\n", t);
          }
     }

     void loadStaCredentials() {
          const String defaultFirmwareName = sanitizeMetadataValue(
              resolveDefaultDeviceId(),
              String("ESP8266"));
          String loadedSsid = kDefaultStaSsid;
          String loadedPassword = kDefaultStaPassword;
          String loadedSocketServer = kDefaultSocketServerUrl;
          String loadedSocketToken;
          String loadedMetadataFirmwareName = defaultFirmwareName;
          String loadedMetadataFirmwareVersion = String(kVersionFirmware);
          String loadedMetadataSensorVersion = String(kSensorVersion);
          String loadedMetadataSite = String(kMetadataSite);
          String loadedMetadataZone = String(kMetadataZone);
          uint32_t loadedDataPackagesFlags = kDataPackagesDefaultFlags;
          uint32_t loadedTelemetryIntervalMs = kDefaultSocketTelemetryIntervalMs;
          uint32_t loadedConnectionIntervalMs = kSocketHeartbeatIntervalMs;
          uint32_t loadedMetadataIntervalMs = kDefaultSocketMetadataIntervalMs;

          EEPROM.begin(kEepromSize);
          char ssidBuf[65] = {0};
          char passBuf[65] = {0};
          char socketServerBuf[129] = {0};
          char socketTokenBuf[65] = {0};
          for (size_t i = 0; i < 64; ++i) {
               ssidBuf[i] = static_cast<char>(EEPROM.read(i));
               passBuf[i] = static_cast<char>(EEPROM.read(64 + i));
               socketTokenBuf[i] = static_cast<char>(EEPROM.read(256 + i));
          }
          for (size_t i = 0; i < 128; ++i) {
               socketServerBuf[i] = static_cast<char>(EEPROM.read(128 + i));
          }
          ssidBuf[64] = '\0';
          passBuf[64] = '\0';
          socketServerBuf[128] = '\0';
          socketTokenBuf[64] = '\0';
          const bool ssidValid = isValidWifiField(ssidBuf, 64, false);
          const bool passValid = isValidWifiField(passBuf, 64, true);
          const bool socketServerValid = isValidWifiField(socketServerBuf, 128, true);
          const bool socketTokenValid = isValidWifiField(socketTokenBuf, 64, true);
          if (ssidValid && passValid) {
               loadedSsid = String(ssidBuf);
               loadedPassword = String(passBuf);
               if (socketServerValid) {
                    String socketServerValue = String(socketServerBuf);
                    socketServerValue.trim();
                    if (!socketServerValue.isEmpty()) {
                         loadedSocketServer = socketServerValue;
                    }
               }
               if (socketTokenValid) {
                    loadedSocketToken = String(socketTokenBuf);
               }
          } else {
               for (size_t i = 0; i < kEepromSize; ++i) {
                    EEPROM.write(i, 0);
               }
               EEPROM.commit();
               if (kEnableWifiLogs) {
                    logPrintln("[WiFi] Invalid STA credentials in EEPROM. Cleared.");
               }
          }

          const uint8_t magic0 = EEPROM.read(kEepromDataPackagesOffset);
          const uint8_t magic1 = EEPROM.read(kEepromDataPackagesOffset + 1);
          const uint8_t magic2 = EEPROM.read(kEepromDataPackagesOffset + 2);
          const uint8_t magic3 = EEPROM.read(kEepromDataPackagesOffset + 3);
          const bool hasDataPackagesConfig = magic0 == kDataPackagesMagic0 && magic1 == kDataPackagesMagic1 &&
                                             magic2 == kDataPackagesMagic2 && magic3 == kDataPackagesMagic3;
          if (hasDataPackagesConfig) {
               const uint8_t storageVersion = EEPROM.read(kEepromDataPackagesOffset + 4);
               if (storageVersion >= 2) {
                    uint32_t flags = 0;
                    flags |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 5));
                    flags |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 6)) << 8;
                    flags |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 7)) << 16;
                    flags |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 8)) << 24;
                    loadedDataPackagesFlags = flags;

                    uint32_t intervalMs = 0;
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 9));
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 10)) << 8;
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 11)) << 16;
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 12)) << 24;
                    if (intervalMs > 0) {
                         loadedTelemetryIntervalMs = intervalMs;
                    }

                    uint32_t connectionMs = 0;
                    connectionMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 13));
                    connectionMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 14)) << 8;
                    connectionMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 15)) << 16;
                    connectionMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 16)) << 24;
                    if (connectionMs > 0) {
                         loadedConnectionIntervalMs = connectionMs;
                    }

                    uint32_t metadataMs = 0;
                    metadataMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 17));
                    metadataMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 18)) << 8;
                    metadataMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 19)) << 16;
                    metadataMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 20)) << 24;
                    if (metadataMs > 0) {
                         loadedMetadataIntervalMs = metadataMs;
                    }
                    if (storageVersion < 3) {
                         loadedDataPackagesFlags |= (kPkgFlagSpectrumX | kPkgFlagSpectrumY | kPkgFlagSpectrumZ);
                    }
               } else {
                    loadedDataPackagesFlags = EEPROM.read(kEepromDataPackagesOffset + 4);
                    uint32_t intervalMs = 0;
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 5));
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 6)) << 8;
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 7)) << 16;
                    intervalMs |= static_cast<uint32_t>(EEPROM.read(kEepromDataPackagesOffset + 8)) << 24;
                    if (intervalMs > 0) {
                         loadedTelemetryIntervalMs = intervalMs;
                    }
                    loadedDataPackagesFlags |= (kPkgFlagSpectrumX | kPkgFlagSpectrumY | kPkgFlagSpectrumZ);
               }
          }

          const uint8_t metaMagic0 = EEPROM.read(kEepromMetadataOffset);
          const uint8_t metaMagic1 = EEPROM.read(kEepromMetadataOffset + 1);
          const uint8_t metaMagic2 = EEPROM.read(kEepromMetadataOffset + 2);
          const uint8_t metaMagic3 = EEPROM.read(kEepromMetadataOffset + 3);
          const bool hasMetadataConfig = metaMagic0 == kMetadataMagic0 && metaMagic1 == kMetadataMagic1 &&
                                         metaMagic2 == kMetadataMagic2 && metaMagic3 == kMetadataMagic3;
          bool metadataConfigNeedsUpgrade = !hasMetadataConfig;
          if (hasMetadataConfig) {
               const uint8_t metadataVersion = EEPROM.read(kEepromMetadataOffset + 4);
               if (metadataVersion >= 1) {
                    auto readMetadataField = [&](size_t fieldOffset, const String& fallback) -> String {
                         char buf[kMetadataFieldStorageLen + 1] = {0};
                         for (size_t i = 0; i < kMetadataFieldStorageLen; ++i) {
                              buf[i] = static_cast<char>(EEPROM.read(fieldOffset + i));
                         }
                         buf[kMetadataFieldStorageLen] = '\0';
                         if (!isValidWifiField(buf, kMetadataFieldStorageLen, true)) {
                              return fallback;
                         }
                         return sanitizeMetadataValue(String(buf), fallback);
                    };

                    const size_t metadataFieldBase = kEepromMetadataOffset + 5;
                    loadedMetadataFirmwareName = readMetadataField(
                        metadataFieldBase,
                        defaultFirmwareName);
                    loadedMetadataSensorVersion = readMetadataField(
                        metadataFieldBase + kMetadataFieldStorageLen,
                        String(kSensorVersion));
                    loadedMetadataSite = readMetadataField(
                        metadataFieldBase + (kMetadataFieldStorageLen * 2),
                        String(kMetadataSite));
                    loadedMetadataZone = readMetadataField(
                        metadataFieldBase + (kMetadataFieldStorageLen * 3),
                        String(kMetadataZone));
                    if (metadataVersion >= 2) {
                         loadedMetadataFirmwareVersion = readMetadataField(
                             metadataFieldBase + (kMetadataFieldStorageLen * 4),
                             String(kVersionFirmware));
                    } else {
                         metadataConfigNeedsUpgrade = true;
                    }
               }
          }
          EEPROM.end();

          const String firmwareVersionDefault = sanitizeMetadataValue(
              String(kVersionFirmware),
              String("1.0.0"));
          loadedMetadataFirmwareVersion = sanitizeMetadataValue(
              loadedMetadataFirmwareVersion,
              firmwareVersionDefault);
          bool persistMetadataAfterLoad = metadataConfigNeedsUpgrade;
          if (loadedMetadataFirmwareVersion != firmwareVersionDefault) {
               loadedMetadataFirmwareVersion = firmwareVersionDefault;
               persistMetadataAfterLoad = true;
          }

          DataPackagesConfig loadedPackages =
              dataPackagesConfigFromFlags(
                  loadedDataPackagesFlags,
                  loadedTelemetryIntervalMs,
                  loadedConnectionIntervalMs,
                  loadedMetadataIntervalMs);

          {
               StateLock lock;
               staSsid = loadedSsid;
               staPassword = loadedPassword;
               socketServerUrl = loadedSocketServer;
               socketToken = loadedSocketToken;
               dataPackagesConfig = loadedPackages;
               metadataFirmwareName = loadedMetadataFirmwareName;
               metadataFirmwareVersion = loadedMetadataFirmwareVersion;
               metadataSensorVersion = loadedMetadataSensorVersion;
               metadataSite = loadedMetadataSite;
               metadataZone = loadedMetadataZone;
          }

          if (persistMetadataAfterLoad) {
               saveStaCredentials(loadedSsid, loadedPassword);
          }
     }

     void saveStaCredentials(const String& ssid, const String& password) {
          const String defaultFirmwareName = sanitizeMetadataValue(
              resolveDefaultDeviceId(),
              String("ESP8266"));
          String socketServerSnapshot;
          String socketTokenSnapshot;
          String metadataFirmwareSnapshot;
          String metadataFirmwareVersionSnapshot;
          String metadataSensorSnapshot;
          String metadataSiteSnapshot;
          String metadataZoneSnapshot;
          DataPackagesConfig dataPackagesSnapshot;
          {
               StateLock lock;
               socketServerSnapshot = socketServerUrl;
               socketTokenSnapshot = socketToken;
               metadataFirmwareSnapshot = metadataFirmwareName;
               metadataFirmwareVersionSnapshot = metadataFirmwareVersion;
               metadataSensorSnapshot = metadataSensorVersion;
               metadataSiteSnapshot = metadataSite;
               metadataZoneSnapshot = metadataZone;
               dataPackagesSnapshot = dataPackagesConfig;
          }
          metadataFirmwareSnapshot = sanitizeMetadataValue(metadataFirmwareSnapshot, defaultFirmwareName);
          metadataFirmwareVersionSnapshot = sanitizeMetadataValue(metadataFirmwareVersionSnapshot, String(kVersionFirmware));
          metadataSensorSnapshot = sanitizeMetadataValue(metadataSensorSnapshot, String(kSensorVersion));
          metadataSiteSnapshot = sanitizeMetadataValue(metadataSiteSnapshot, String(kMetadataSite));
          metadataZoneSnapshot = sanitizeMetadataValue(metadataZoneSnapshot, String(kMetadataZone));
          dataPackagesSnapshot = dataPackagesConfigFromFlags(
              dataPackagesFlagsFromConfig(dataPackagesSnapshot),
              dataPackagesSnapshot.telemetryIntervalMs,
              dataPackagesSnapshot.connectionIntervalMs,
              dataPackagesSnapshot.metadataIntervalMs);
          const uint32_t dataPackagesFlags = dataPackagesFlagsFromConfig(dataPackagesSnapshot);
          EEPROM.begin(kEepromSize);
          for (size_t i = 0; i < kEepromSize; ++i) {
               EEPROM.write(i, 0);
          }
          for (size_t i = 0; i < 64; ++i) {
               const uint8_t s = (i < ssid.length()) ? static_cast<uint8_t>(ssid[i]) : 0;
               const uint8_t p = (i < password.length()) ? static_cast<uint8_t>(password[i]) : 0;
               const uint8_t token = (i < socketTokenSnapshot.length()) ? static_cast<uint8_t>(socketTokenSnapshot[i]) : 0;
               EEPROM.write(i, s);
               EEPROM.write(64 + i, p);
               EEPROM.write(256 + i, token);
          }
          for (size_t i = 0; i < 128; ++i) {
               const uint8_t server = (i < socketServerSnapshot.length()) ? static_cast<uint8_t>(socketServerSnapshot[i]) : 0;
               EEPROM.write(128 + i, server);
          }
          EEPROM.write(kEepromDataPackagesOffset, kDataPackagesMagic0);
          EEPROM.write(kEepromDataPackagesOffset + 1, kDataPackagesMagic1);
          EEPROM.write(kEepromDataPackagesOffset + 2, kDataPackagesMagic2);
          EEPROM.write(kEepromDataPackagesOffset + 3, kDataPackagesMagic3);
          EEPROM.write(kEepromDataPackagesOffset + 4, kDataPackagesStorageVersion);
          EEPROM.write(kEepromDataPackagesOffset + 5, static_cast<uint8_t>(dataPackagesFlags & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 6, static_cast<uint8_t>((dataPackagesFlags >> 8) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 7, static_cast<uint8_t>((dataPackagesFlags >> 16) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 8, static_cast<uint8_t>((dataPackagesFlags >> 24) & 0xFFu));
          const uint32_t telemetryMs = dataPackagesSnapshot.telemetryIntervalMs;
          const uint32_t connectionMs = dataPackagesSnapshot.connectionIntervalMs;
          const uint32_t metadataMs = dataPackagesSnapshot.metadataIntervalMs;
          EEPROM.write(kEepromDataPackagesOffset + 9, static_cast<uint8_t>(telemetryMs & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 10, static_cast<uint8_t>((telemetryMs >> 8) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 11, static_cast<uint8_t>((telemetryMs >> 16) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 12, static_cast<uint8_t>((telemetryMs >> 24) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 13, static_cast<uint8_t>(connectionMs & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 14, static_cast<uint8_t>((connectionMs >> 8) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 15, static_cast<uint8_t>((connectionMs >> 16) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 16, static_cast<uint8_t>((connectionMs >> 24) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 17, static_cast<uint8_t>(metadataMs & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 18, static_cast<uint8_t>((metadataMs >> 8) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 19, static_cast<uint8_t>((metadataMs >> 16) & 0xFFu));
          EEPROM.write(kEepromDataPackagesOffset + 20, static_cast<uint8_t>((metadataMs >> 24) & 0xFFu));

          EEPROM.write(kEepromMetadataOffset, kMetadataMagic0);
          EEPROM.write(kEepromMetadataOffset + 1, kMetadataMagic1);
          EEPROM.write(kEepromMetadataOffset + 2, kMetadataMagic2);
          EEPROM.write(kEepromMetadataOffset + 3, kMetadataMagic3);
          EEPROM.write(kEepromMetadataOffset + 4, kMetadataStorageVersion);
          const size_t metadataFieldBase = kEepromMetadataOffset + 5;
          auto writeMetadataField = [&](size_t fieldOffset, const String& value) {
               for (size_t i = 0; i < kMetadataFieldStorageLen; ++i) {
                    const uint8_t c = (i < value.length()) ? static_cast<uint8_t>(value[i]) : 0;
                    EEPROM.write(fieldOffset + i, c);
               }
          };
          writeMetadataField(metadataFieldBase, metadataFirmwareSnapshot);
          writeMetadataField(metadataFieldBase + kMetadataFieldStorageLen, metadataSensorSnapshot);
          writeMetadataField(metadataFieldBase + (kMetadataFieldStorageLen * 2), metadataSiteSnapshot);
          writeMetadataField(metadataFieldBase + (kMetadataFieldStorageLen * 3), metadataZoneSnapshot);
          writeMetadataField(metadataFieldBase + (kMetadataFieldStorageLen * 4), metadataFirmwareVersionSnapshot);
          EEPROM.commit();
          EEPROM.end();
     }

     void connectStaIfConfigured(bool force = false) {
          String ssid;
          String password;
          const uint32_t now = millis();

          {
               StateLock lock;
               if (staSsid.isEmpty()) {
                    return;
               }
               if (!force && (WiFi.status() == WL_CONNECTED || staConnectRequested)) {
                    return;
               }
               ssid = staSsid;
               password = staPassword;
               staConnectRequested = true;
               lastStaConnectAttemptMs = now;
          }

          if (kEnableWifiLogs) {
               logPrintf("[WiFi] STA connect request to SSID: %s\n", ssid.c_str());
          }
          WiFi.begin(ssid.c_str(), password.c_str());
     }

     void maintainWifi() {
          const uint32_t now = millis();
          if (now - lastWifiMaintenanceMs < kStaReconnectIntervalMs) {
               return;
          }
          lastWifiMaintenanceMs = now;

          const wl_status_t staStatus = WiFi.status();
          if (lastStaStatus != static_cast<int>(staStatus)) {
               lastStaStatus = static_cast<int>(staStatus);
               if (kEnableWifiLogs) {
                    logPrintf("[WiFi] STA status => %s (%d)\n", wifiStatusText(staStatus), static_cast<int>(staStatus));
               }
               if (kEnableWifiLogs && staStatus == WL_CONNECTED) {
                    logPrintf("[WiFi] STA IP: %s\n", WiFi.localIP().toString().c_str());
               }
          }

          bool staConfigured = false;
          String staSsidSnapshot;
          {
               StateLock lock;
               staConfigured = !staSsid.isEmpty();
               staSsidSnapshot = staSsid;
          }

          if (staStatus != WL_CONNECTED && staConfigured) {
               bool shouldLogDisconnected = false;
               uint32_t reconnectIntervalMs = kStaReconnectIntervalDisconnectedMs;
               if (staStatus == WL_CONNECTION_LOST) {
                    reconnectIntervalMs = kStaReconnectIntervalConnectionLostMs;
               } else if (staStatus == WL_NO_SSID_AVAIL) {
                    reconnectIntervalMs = kStaReconnectIntervalNoSsidMs;
               } else if (staStatus == WL_CONNECT_FAILED
#if defined(ARDUINO_ARCH_ESP8266)
                          || staStatus == WL_WRONG_PASSWORD
#endif
               ) {
                    reconnectIntervalMs = kStaReconnectIntervalAuthFailMs;
               }
               {
                    StateLock lock;
                    if (staConnectedLogged && !staDisconnectedLogged) {
                         staDisconnectedLogged = true;
                         shouldLogDisconnected = true;
                    }
                    staConnectedLogged = false;
               }
               if (shouldLogDisconnected) {
                    if (kEnableWifiLogs) {
                         logPrintln("[WiFi] STA disconnected. Reconnecting...");
                    }
               }
               const bool shouldRetryNow =
                   (lastStaConnectAttemptMs == 0) ||
                   (now - lastStaConnectAttemptMs >= reconnectIntervalMs);
               if (shouldRetryNow) {
                    connectStaIfConfigured(true);
               }

               if (staDisconnectedSinceMs == 0) {
                    staDisconnectedSinceMs = now;
               }
               const uint32_t disconnectedForMs = now - staDisconnectedSinceMs;
               if (disconnectedForMs >= kStaWatchdogDisconnectMs) {
                    if (kEnableWifiLogs) {
                         logPrintln("[WiFi] Watchdog: cycling STA after prolonged disconnect.");
                    }
                    WiFi.disconnect(false);
                    connectStaIfConfigured(true);
                    staDisconnectedSinceMs = now;
               }
               if (staWatchdogRestartArmed && disconnectedForMs >= kStaWatchdogRestartMs) {
                    staWatchdogRestartArmed = false;
                    if (kEnableWifiLogs) {
                         logPrintln("[WiFi] Watchdog: restarting after prolonged STA failure.");
                    }
                    delay(100);
                    ESP.restart();
               }
          } else if (staStatus == WL_CONNECTED) {
               staDisconnectedSinceMs = 0;
               staWatchdogRestartArmed = true;
               bool shouldLogConnected = false;
               {
                    StateLock lock;
                    staConnectRequested = false;
                    if (!staConnectedLogged) {
                         staConnectedLogged = true;
                         staDisconnectedLogged = false;
                         shouldLogConnected = true;
                    }
               }

               if (shouldLogConnected) {
                    if (kEnableWifiLogs) {
                         logPrintf("[WiFi] Connected to SSID: %s\n", staSsidSnapshot.c_str());
                         logPrintf("[WiFi] STA IP: %s\n", WiFi.localIP().toString().c_str());
                    }
               }
          }

          if (kEnableSoftApFallback) {
               const IPAddress apNow = WiFi.softAPIP();
               const bool apReadyNow = !(apNow[0] == 0 && apNow[1] == 0 && apNow[2] == 0 && apNow[3] == 0);

               if (staStatus == WL_CONNECTED && !kKeepSoftApWhenStaConnected && apReadyNow) {
                    WiFi.softAPdisconnect(true);
                    WiFi.mode(WIFI_STA);
                    if (kEnableWifiLogs) {
                         logPrintln("[WiFi] SoftAP disabled while STA connected.");
                    }
               } else if (staStatus != WL_CONNECTED && !apReadyNow) {
                    WiFi.mode(WIFI_AP_STA);
                    if (apSsid.isEmpty()) {
                         apSsid = buildApSsid();
                    }
                    bool apOk = WiFi.softAPConfig(kApIp, kApGateway, kApSubnet);
                    apOk = apOk && WiFi.softAP(apSsid.c_str(), kApPassword);
                    if (kEnableWifiLogs) {
                         if (apOk) {
                              logPrintln("[WiFi] SoftAP restored (STA disconnected).");
                         } else {
                              logPrintln("[WiFi] SoftAP restore failed.");
                         }
                    }
               }
          }
     }

     bool isTransportReadyForSampling() {
          const IPAddress ap = WiFi.softAPIP();
          const bool apReady = !(ap[0] == 0 && ap[1] == 0 && ap[2] == 0 && ap[3] == 0);
          if (apReady) {
               return true;
          }

          bool staConfigured = false;
          {
               StateLock lock;
               staConfigured = !staSsid.isEmpty();
          }

          if (staConfigured) {
               if (WiFi.status() == WL_CONNECTED) {
                    return true;
               }

               const uint32_t sinceBoot = millis() - bootMs;
               if (sinceBoot >= kStaStartupTimeoutMs) {
                    bool shouldNotify = false;
                    {
                         StateLock lock;
                         if (!staTimeoutNotified) {
                              staTimeoutNotified = true;
                              shouldNotify = true;
                         }
                    }
                    if (shouldNotify) {
                         if (kEnableWifiLogs) {
                              logPrintln("[WiFi] STA not connected within timeout; continue without network.");
                         }
                    }
                    return true;
               }
               return false;
          }

          return true;
     }
