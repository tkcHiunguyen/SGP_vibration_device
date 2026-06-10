     class StateLock {
      public:
          StateLock() {
               asm volatile("" ::: "memory");
          }
          ~StateLock() {
               asm volatile("" ::: "memory");
          }
     };

     inline uint32_t crc32Update(uint32_t crc, const uint8_t* data, size_t len) {
          while (len--) {
               crc ^= *data++;
               for (uint8_t i = 0; i < 8; ++i) {
                    crc = (crc & 1u) ? ((crc >> 1) ^ 0xEDB88320u) : (crc >> 1);
               }
          }
          return crc;
     }

     inline void serialWriteWithCrc(const void* ptr, size_t len, uint32_t& crc) {
          const uint8_t* p = static_cast<const uint8_t*>(ptr);
          Serial.write(p, len);
          crc = crc32Update(crc, p, len);
     }

     inline void cooperativeDelayMs(uint32_t ms) {
          delay(ms);
          yield();
     }

     inline void cooperativeYield() {
          yield();
     }

     inline void markHttpActivity() {
          lastHttpActivityMs = millis();
     }

     void appendTerminalLogBytes(const char* text, size_t len) {
          if (!kEnableWebTerminal) {
               return;
          }
          if (text == nullptr || len == 0) {
               return;
          }

          StateLock lock;
          const size_t originalLen = len;
          if (len >= kTerminalLogCapacity) {
               text += (len - kTerminalLogCapacity);
               len = kTerminalLogCapacity;
          }

          const size_t writePos = terminalLogWritePos;
          const size_t firstCopyLen = min(len, kTerminalLogCapacity - writePos);
          memcpy(terminalLogBuffer + writePos, text, firstCopyLen);

          const size_t secondCopyLen = len - firstCopyLen;
          if (secondCopyLen > 0) {
               memcpy(terminalLogBuffer, text + firstCopyLen, secondCopyLen);
          }

          terminalLogWritePos = (writePos + len) & kTerminalLogCapacityMask;
          terminalLogUsed = min(kTerminalLogCapacity, terminalLogUsed + len);
          terminalLogTotalBytes += static_cast<uint32_t>(originalLen);
     }

     inline void appendTerminalLogText(const String& text) {
          appendTerminalLogBytes(text.c_str(), text.length());
     }

     void logPrintln() {
          Serial.println();
          appendTerminalLogBytes("\n", 1);
     }

     void logPrintln(const char* text) {
          if (text == nullptr) {
               Serial.println("(null)");
               appendTerminalLogBytes("(null)\n", 7);
               return;
          }
          Serial.println(text);
          appendTerminalLogBytes(text, strlen(text));
          appendTerminalLogBytes("\n", 1);
     }

     void logPrintf(const char* format, ...) {
          if (format == nullptr) {
               return;
          }
          char buffer[192];
          va_list args;
          va_start(args, format);
          const int written = vsnprintf(buffer, sizeof(buffer), format, args);
          va_end(args);
          if (written <= 0) {
               return;
          }
          const size_t len = static_cast<size_t>(
              written >= static_cast<int>(sizeof(buffer)) ? (sizeof(buffer) - 1) : written);
          Serial.write(reinterpret_cast<const uint8_t*>(buffer), len);
          appendTerminalLogBytes(buffer, len);
     }

     void setHeartbeatLedState(bool on) {
          if (!heartbeatLedInitialized) {
               return;
          }
          const uint8_t activeLevel = kHeartbeatLedActiveLow ? LOW : HIGH;
          const uint8_t idleLevel = kHeartbeatLedActiveLow ? HIGH : LOW;
          digitalWrite(kHeartbeatLedPin, on ? activeLevel : idleLevel);
     }

     uint8_t collectLedDiagCodes(uint8_t* codes, uint8_t maxCodes) {
          if (codes == nullptr || maxCodes == 0) {
               return 0;
          }
          uint8_t count = 0;
          const bool staWanted = !staSsid.isEmpty();
          const bool staOk = WiFi.status() == WL_CONNECTED;
          if (staWanted && !staOk && count < maxCodes) {
               codes[count++] = 0b0011;  // WIFI_ERROR
          }
          if (kEnableSocketIo && socketConfigured && staOk && !socketConnected && count < maxCodes) {
               codes[count++] = 0b0101;  // SOCKET_ERROR
          }
          if (adxlFaultLatched && !sensorOnline && count < maxCodes) {
               codes[count++] = 0b0111;  // ADXL/I2C_ERROR
          }
          return count;
     }

     void triggerHeartbeatLedPulse(uint32_t durationMs = kHeartbeatLedPulseDurationMs) {
          (void)durationMs;
          if (!heartbeatLedInitialized) {
               return;
          }
          heartbeatLedPulseActive = false;
          setHeartbeatLedState(true);
     }

     void updateHeartbeatLed() {
          if (!heartbeatLedInitialized) {
               return;
          }

          uint8_t codes[3] = {0};
          const uint8_t codeCount = collectLedDiagCodes(codes, 3);
          if (codeCount == 0) {
               heartbeatLedPulseActive = false;
               setHeartbeatLedState(true);
               return;
          }

          // Error cycle per one code:
          // ON normally -> OFF 3s -> 4 binary bits (short=0, long=1, MSB first)
          // -> OFF 3s -> ON 5s -> next error code.
          const uint32_t now = millis();
          static uint8_t phase = 0;
          static uint8_t codeCursor = 0;
          static uint8_t activeCode = 0;
          static uint32_t phaseUntilMs = 0;
          static bool initialized = false;

          if (!initialized || static_cast<int32_t>(now - phaseUntilMs) >= 0) {
               initialized = true;
               if (phase == 0) {
                    if (codeCursor >= codeCount) {
                         codeCursor = 0;
                    }
                    activeCode = codes[codeCursor];
               }

               uint32_t durationMs = 800;
               bool on = false;
               switch (phase) {
                    case 0:
                         on = false;
                         durationMs = 3000;  // quiet before code
                         break;
                    case 1:
                    case 3:
                    case 5:
                    case 7: {
                         const uint8_t bitIndex = static_cast<uint8_t>(3 - ((phase - 1) / 2));
                         const bool bit = ((activeCode >> bitIndex) & 0x01u) != 0;
                         on = true;
                         durationMs = bit ? 1500 : 500;
                         break;
                    }
                    case 2:
                    case 4:
                    case 6:
                         on = false;
                         durationMs = 800;  // gap between bits
                         break;
                    case 8:
                         on = false;
                         durationMs = 3000;  // quiet after code
                         break;
                    case 9:
                    default:
                         on = true;
                         durationMs = 5000;  // normal ON window before next code
                         break;
               }

               setHeartbeatLedState(on);
               phaseUntilMs = now + durationMs;
               ++phase;
               if (phase > 9) {
                    phase = 0;
                    ++codeCursor;
                    if (codeCursor >= codeCount) {
                         codeCursor = 0;
                    }
               }
          }
     }

     void setupHeartbeatLed() {
          pinMode(kHeartbeatLedPin, OUTPUT);
          heartbeatLedInitialized = true;
          heartbeatLedPulseActive = false;
          heartbeatLedPulseUntilMs = 0;
          lastHeartbeatLedPulseMs = millis();
          setHeartbeatLedState(true);
     }

     uint32_t platformResetReasonCode() {
          auto* info = ESP.getResetInfoPtr();
          if (info == nullptr) {
               return 0;
          }
          return static_cast<uint32_t>(info->reason);
     }

     String platformResetReasonText() {
          return ESP.getResetReason();
     }

     uint32_t platformHeapTotal(uint32_t freeHeapHint = 0) {
          // ESP8266 core does not expose a direct "total heap" API.
          // Keep a conservative runtime estimate using the max observed free heap
          // since boot so dashboard metrics remain meaningful.
          static uint32_t heapTotalEstimate = 0;
          const uint32_t freeNow = freeHeapHint > 0 ? freeHeapHint : ESP.getFreeHeap();
          if (freeNow > heapTotalEstimate) {
               heapTotalEstimate = freeNow;
          }
          return heapTotalEstimate;
     }

     uint32_t platformMinFreeHeap() {
          return 0;
     }

     uint32_t platformLargestHeapBlock() {
          return ESP.getMaxFreeBlockSize();
     }

     uint64_t platformDeviceMac48() {
          uint8_t mac[6] = {0};
          WiFi.macAddress(mac);
          uint64_t value = 0;
          for (uint8_t i = 0; i < 6; ++i) {
               value = (value << 8) | mac[i];
          }
          return value;
     }

     uint32_t fnv1a32Update(uint32_t hash, const uint8_t* data, size_t len) {
          while (len--) {
               hash ^= *data++;
               hash *= 16777619u;
          }
          return hash;
     }

     void formatUuidText(const uint8_t uuidBytes[16], char* out, size_t outSize) {
          snprintf(
              out, outSize,
              "%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X",
              uuidBytes[0], uuidBytes[1], uuidBytes[2], uuidBytes[3],
              uuidBytes[4], uuidBytes[5], uuidBytes[6], uuidBytes[7],
              uuidBytes[8], uuidBytes[9], uuidBytes[10], uuidBytes[11],
              uuidBytes[12], uuidBytes[13], uuidBytes[14], uuidBytes[15]);
     }

     void buildDeviceUuid() {
          const uint64_t mac = platformDeviceMac48();
          uint8_t macBytes[6] = {0};
          for (uint8_t i = 0; i < 6; ++i) {
               macBytes[i] = static_cast<uint8_t>((mac >> (8 * (5 - i))) & 0xFFu);
          }

          // Build a stable UUID from MAC via multiple hash rounds.
          // This keeps identity deterministic per chip but avoids a UUID that
          // visually resembles the raw MAC/deviceId.
          constexpr char kUuidNamespace[] = "vibration-device-uuid-v2";
          const uint32_t seeds[4] = {0x811C9DC5u, 0x9E3779B9u, 0xA24BAEDCu, 0xC2B2AE35u};
          for (uint8_t block = 0; block < 4; ++block) {
               uint32_t hash = seeds[block];
               hash = fnv1a32Update(
                   hash,
                   reinterpret_cast<const uint8_t*>(kUuidNamespace),
                   sizeof(kUuidNamespace) - 1);
               hash = fnv1a32Update(hash, macBytes, sizeof(macBytes));
               hash = fnv1a32Update(hash, &block, sizeof(block));
               deviceUuid[block * 4 + 0] = static_cast<uint8_t>((hash >> 24) & 0xFFu);
               deviceUuid[block * 4 + 1] = static_cast<uint8_t>((hash >> 16) & 0xFFu);
               deviceUuid[block * 4 + 2] = static_cast<uint8_t>((hash >> 8) & 0xFFu);
               deviceUuid[block * 4 + 3] = static_cast<uint8_t>(hash & 0xFFu);
          }

          // Mark as UUIDv5-style (name-based) and RFC 4122 variant.
          deviceUuid[6] = static_cast<uint8_t>((deviceUuid[6] & 0x0Fu) | 0x50u);
          deviceUuid[8] = static_cast<uint8_t>((deviceUuid[8] & 0x3Fu) | 0x80u);

          formatUuidText(deviceUuid, deviceUuidText, sizeof(deviceUuidText));
     }

     void buildTelemetryUuid(uint32_t frameSeqValue, char* out, size_t outSize) {
          uint8_t telemetryUuid[16] = {0};
          const uint8_t frameBytes[4] = {
              static_cast<uint8_t>((frameSeqValue >> 24) & 0xFFu),
              static_cast<uint8_t>((frameSeqValue >> 16) & 0xFFu),
              static_cast<uint8_t>((frameSeqValue >> 8) & 0xFFu),
              static_cast<uint8_t>(frameSeqValue & 0xFFu),
          };

          const uint32_t seeds[4] = {0x811C9DC5u, 0x9E3779B9u, 0xA24BAEDCu, 0xC2B2AE35u};
          for (uint8_t block = 0; block < 4; ++block) {
               uint32_t hash = seeds[block];
               hash = fnv1a32Update(hash, deviceUuid, sizeof(deviceUuid));
               hash = fnv1a32Update(hash, frameBytes, sizeof(frameBytes));
               hash = fnv1a32Update(hash, &block, sizeof(block));
               telemetryUuid[block * 4 + 0] = static_cast<uint8_t>((hash >> 24) & 0xFFu);
               telemetryUuid[block * 4 + 1] = static_cast<uint8_t>((hash >> 16) & 0xFFu);
               telemetryUuid[block * 4 + 2] = static_cast<uint8_t>((hash >> 8) & 0xFFu);
               telemetryUuid[block * 4 + 3] = static_cast<uint8_t>(hash & 0xFFu);
          }

          telemetryUuid[6] = static_cast<uint8_t>((telemetryUuid[6] & 0x0Fu) | 0x50u);
          telemetryUuid[8] = static_cast<uint8_t>((telemetryUuid[8] & 0x3Fu) | 0x80u);
          formatUuidText(telemetryUuid, out, outSize);
     }
