     bool adxlWriteReg(uint8_t reg, uint8_t value) {
          Wire.beginTransmission(ADXL345_ADDR);
          Wire.write(reg);
          Wire.write(value);
          return Wire.endTransmission() == 0;
     }

     bool adxlReadReg(uint8_t reg, uint8_t& value) {
          Wire.beginTransmission(ADXL345_ADDR);
          Wire.write(reg);
          if (Wire.endTransmission(false) != 0) {
               return false;
          }
          if (Wire.requestFrom(static_cast<int>(ADXL345_ADDR), 1) != 1) {
               return false;
          }
          value = Wire.read();
          return true;
     }

     bool adxlReadRegs(uint8_t reg, uint8_t* data, size_t len) {
          Wire.beginTransmission(ADXL345_ADDR);
          Wire.write(reg);
          if (Wire.endTransmission(false) != 0) {
               return false;
          }
          if (Wire.requestFrom(static_cast<int>(ADXL345_ADDR), static_cast<int>(len)) != static_cast<int>(len)) {
               return false;
          }
          for (size_t i = 0; i < len; ++i) {
               data[i] = Wire.read();
          }
          return true;
     }

     bool adxlReadXYZRaw(int16_t& x, int16_t& y, int16_t& z) {
          uint8_t raw[6] = {0};
          if (!adxlReadRegs(REG_DATAX0, raw, sizeof(raw))) {
               return false;
          }

          x = static_cast<int16_t>((raw[1] << 8) | raw[0]);
          y = static_cast<int16_t>((raw[3] << 8) | raw[2]);
          z = static_cast<int16_t>((raw[5] << 8) | raw[4]);
          return true;
     }

     uint8_t adxlFifoEntries() {
          uint8_t status = 0;
          if (!adxlReadReg(REG_FIFO_STATUS, status)) {
               return 0;
          }
          return status & 0x3F;
     }

     String wifiModeText() {
          const WiFiMode_t mode = WiFi.getMode();
          if (mode == WIFI_AP_STA)
               return "AP+STA";
          if (mode == WIFI_STA)
               return "STA";
          if (mode == WIFI_AP)
               return "AP";
          return "OFF";
     }

     const char* wifiSignalQualityText(int32_t rssiDbm) {
          if (rssiDbm >= -55)
               return "Excellent";
          if (rssiDbm >= -67)
               return "Good";
          if (rssiDbm >= -75)
               return "Fair";
          if (rssiDbm >= -85)
               return "Weak";
          return "Poor";
     }

     const char* wifiStatusText(wl_status_t status) {
          switch (status) {
               case WL_IDLE_STATUS:
                    return "IDLE";
               case WL_NO_SSID_AVAIL:
                    return "NO_SSID";
               case WL_SCAN_COMPLETED:
                    return "SCAN_DONE";
               case WL_CONNECTED:
                    return "CONNECTED";
               case WL_CONNECT_FAILED:
                    return "CONNECT_FAILED";
               case WL_CONNECTION_LOST:
                    return "CONNECTION_LOST";
#if defined(ARDUINO_ARCH_ESP8266)
               case WL_WRONG_PASSWORD:
                    return "WRONG_PASSWORD";
#endif
               case WL_DISCONNECTED:
                    return "DISCONNECTED";
               default:
                    return "UNKNOWN";
          }
     }

     struct SocketEndpoint {
          bool valid = false;
          bool secure = false;
          String host;
          uint16_t port = 0;
          String path = "/socket.io/";
     };

     String urlEncode(const String& input) {
          static const char* kHex = "0123456789ABCDEF";
          String out;
          out.reserve(input.length() * 3);
          for (size_t i = 0; i < input.length(); ++i) {
               const uint8_t c = static_cast<uint8_t>(input[i]);
               const bool safe = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                                 c == '-' || c == '_' || c == '.' || c == '~';
               if (safe) {
                    out += static_cast<char>(c);
                    continue;
               }
               out += '%';
               out += kHex[(c >> 4) & 0x0Fu];
               out += kHex[c & 0x0Fu];
          }
          return out;
     }

     String jsonEscape(const String& input) {
          String out = input;
          out.replace("\\", "\\\\");
          out.replace("\"", "\\\"");
          return out;
     }

     bool parseSocketServerUrl(const String& rawUrl, SocketEndpoint& out) {
          String url = rawUrl;
          url.trim();
          if (url.isEmpty()) {
               return false;
          }

          out = SocketEndpoint{};
          if (url.startsWith("wss://")) {
               out.secure = true;
               url.remove(0, 6);
          } else if (url.startsWith("https://")) {
               out.secure = true;
               url.remove(0, 8);
          } else if (url.startsWith("ws://")) {
               url.remove(0, 5);
          } else if (url.startsWith("http://")) {
               url.remove(0, 7);
          }

          int slashIndex = url.indexOf('/');
          String authority = slashIndex >= 0 ? url.substring(0, slashIndex) : url;
          String path = slashIndex >= 0 ? url.substring(slashIndex) : String("/socket.io/");
          if (authority.isEmpty()) {
               return false;
          }
          if (path.isEmpty()) {
               path = "/socket.io/";
          }
          if (!path.startsWith("/")) {
               path = "/" + path;
          }

          String host;
          uint16_t port = out.secure ? 443 : 80;
          if (authority.startsWith("[")) {
               int endBracket = authority.indexOf(']');
               if (endBracket < 0) {
                    return false;
               }
               host = authority.substring(1, endBracket);
               if (endBracket + 1 < authority.length() && authority[endBracket + 1] == ':') {
                    const long parsedPort = authority.substring(endBracket + 2).toInt();
                    if (parsedPort <= 0 || parsedPort > 65535) {
                         return false;
                    }
                    port = static_cast<uint16_t>(parsedPort);
               }
          } else {
               int colonIndex = authority.lastIndexOf(':');
               if (colonIndex > 0 && authority.indexOf(':') == colonIndex) {
                    host = authority.substring(0, colonIndex);
                    const long parsedPort = authority.substring(colonIndex + 1).toInt();
                    if (parsedPort <= 0 || parsedPort > 65535) {
                         return false;
                    }
                    port = static_cast<uint16_t>(parsedPort);
               } else {
                    host = authority;
               }
          }

          host.trim();
          if (host.isEmpty()) {
               return false;
          }

          out.host = host;
          out.port = port;
          out.path = path;
          out.valid = true;
          return true;
     }

     bool containsBytePattern(const uint8_t* data, size_t dataLen, const char* pattern) {
          if (data == nullptr || pattern == nullptr) {
               return false;
          }
          const size_t patternLen = strlen(pattern);
          if (patternLen == 0 || dataLen < patternLen) {
               return false;
          }
          for (size_t i = 0; i + patternLen <= dataLen; ++i) {
               if (memcmp(data + i, pattern, patternLen) == 0) {
                    return true;
               }
          }
          return false;
     }

     bool extractJsonStringFieldFromSocketPayload(
         const uint8_t* payload,
         size_t length,
         const char* key,
         char* out,
         size_t outSize) {
          if (out == nullptr || outSize < 2) {
               return false;
          }
          out[0] = '\0';
          if (payload == nullptr || length == 0 || key == nullptr || key[0] == '\0') {
               return false;
          }

          const size_t keyLen = strlen(key);
          size_t pos = 0;
          bool foundKey = false;
          for (size_t i = 0; i + keyLen + 2 <= length; ++i) {
               if (payload[i] != '"' || payload[i + keyLen + 1] != '"') {
                    continue;
               }
               if (memcmp(payload + i + 1, key, keyLen) == 0) {
                    pos = i + keyLen + 2;
                    foundKey = true;
                    break;
               }
          }
          if (!foundKey) {
               return false;
          }

          while (pos < length && payload[pos] != ':') {
               ++pos;
          }
          if (pos >= length) {
               return false;
          }
          ++pos;
          while (pos < length &&
                 (payload[pos] == ' ' || payload[pos] == '\t' || payload[pos] == '\r' || payload[pos] == '\n')) {
               ++pos;
          }
          if (pos >= length || payload[pos] != '"') {
               return false;
          }
          ++pos;

          size_t w = 0;
          while (pos < length && w + 1 < outSize) {
               char c = static_cast<char>(payload[pos++]);
               if (c == '\\' && pos < length) {
                    c = static_cast<char>(payload[pos++]);
                    out[w++] = c;
                    continue;
               }
               if (c == '"') {
                    out[w] = '\0';
                    return w > 0;
               }
               out[w++] = c;
          }

          out[w] = '\0';
          return w > 0;
     }

     String resolveDefaultDeviceId() {
          const uint64_t mac = platformDeviceMac48();
          char fallback[32];
          snprintf(
              fallback,
              sizeof(fallback),
              "ESP-%02X%02X%02X%02X%02X%02X",
              static_cast<unsigned>((mac >> 40) & 0xFFu),
              static_cast<unsigned>((mac >> 32) & 0xFFu),
              static_cast<unsigned>((mac >> 24) & 0xFFu),
              static_cast<unsigned>((mac >> 16) & 0xFFu),
              static_cast<unsigned>((mac >> 8) & 0xFFu),
              static_cast<unsigned>(mac & 0xFFu));
          return String(fallback);
     }

     String buildApSsid() {
          const uint64_t mac = platformDeviceMac48();
          const uint32_t suffix = static_cast<uint32_t>(mac & 0xFFFFFFULL);
          char ssid[32];
          snprintf(ssid, sizeof(ssid), "%s%06lX", kApSsidPrefix, static_cast<unsigned long>(suffix));
          return String(ssid);
     }

     constexpr uint32_t kPkgFlagTelemetryEnabled = 1u << 0;
     constexpr uint32_t kPkgFlagVibration = 1u << 1;
     constexpr uint32_t kPkgFlagTemperature = 1u << 2;
     constexpr uint32_t kPkgFlagAx = 1u << 3;
     constexpr uint32_t kPkgFlagAy = 1u << 4;
     constexpr uint32_t kPkgFlagAz = 1u << 5;
     constexpr uint32_t kPkgFlagSignal = 1u << 6;
     constexpr uint32_t kPkgFlagConnectionEnabled = 1u << 8;
     constexpr uint32_t kPkgFlagMetadataEnabled = 1u << 9;
     constexpr uint32_t kPkgFlagMetaFirmware = 1u << 10;
     constexpr uint32_t kPkgFlagMetaSensor = 1u << 11;
     constexpr uint32_t kPkgFlagMetaSite = 1u << 12;
     constexpr uint32_t kPkgFlagMetaZone = 1u << 13;
     constexpr uint32_t kPkgFlagMetaUuid = 1u << 14;
     constexpr uint32_t kPkgFlagMetaDeviceId = 1u << 15;
     constexpr uint32_t kPkgFlagSpectrumX = 1u << 16;
     constexpr uint32_t kPkgFlagSpectrumY = 1u << 17;
     constexpr uint32_t kPkgFlagSpectrumZ = 1u << 18;
     constexpr uint32_t kDataPackagesDefaultFlags =
         kPkgFlagTelemetryEnabled | kPkgFlagVibration | kPkgFlagTemperature | kPkgFlagAx | kPkgFlagAy | kPkgFlagAz |
         kPkgFlagSignal | kPkgFlagSpectrumX | kPkgFlagSpectrumY | kPkgFlagSpectrumZ |
         kPkgFlagConnectionEnabled | kPkgFlagMetadataEnabled |
         kPkgFlagMetaFirmware | kPkgFlagMetaSensor | kPkgFlagMetaSite | kPkgFlagMetaZone | kPkgFlagMetaUuid |
         kPkgFlagMetaDeviceId;
