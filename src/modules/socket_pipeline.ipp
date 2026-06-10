     bool hasAnySpectrumField(const DataPackagesConfig& cfg) {
          return cfg.includeSpectrumX || cfg.includeSpectrumY || cfg.includeSpectrumZ;
     }

     bool hasAnyTelemetryField(const DataPackagesConfig& cfg) {
          return cfg.includeVibration || cfg.includeTemperature || cfg.includeAx || cfg.includeAy || cfg.includeAz ||
                 hasAnySpectrumField(cfg);
     }

     bool hasAnyMetadataField(const DataPackagesConfig& cfg) {
          return cfg.includeMetaFirmware || cfg.includeMetaSensor || cfg.includeMetaSite || cfg.includeMetaZone ||
                 cfg.includeMetaUuid || cfg.includeMetaDeviceId;
     }

     uint32_t sanitizeTelemetryIntervalMs(uint32_t intervalMs) {
          if (intervalMs < kMinSocketTelemetryIntervalMs) {
               return kMinSocketTelemetryIntervalMs;
          }
          if (intervalMs > kMaxSocketTelemetryIntervalMs) {
               return kMaxSocketTelemetryIntervalMs;
          }
          return intervalMs;
     }

     uint32_t dataPackagesFlagsFromConfig(const DataPackagesConfig& cfg) {
          uint32_t flags = 0;
          if (cfg.telemetryEnabled) {
               flags |= kPkgFlagTelemetryEnabled;
          }
          if (cfg.includeVibration) {
               flags |= kPkgFlagVibration;
          }
          if (cfg.includeTemperature) {
               flags |= kPkgFlagTemperature;
          }
          if (cfg.includeAx) {
               flags |= kPkgFlagAx;
          }
          if (cfg.includeAy) {
               flags |= kPkgFlagAy;
          }
          if (cfg.includeAz) {
               flags |= kPkgFlagAz;
          }
          if (cfg.includeSignal) {
               flags |= kPkgFlagSignal;
          }
          if (cfg.includeSpectrumX) {
               flags |= kPkgFlagSpectrumX;
          }
          if (cfg.includeSpectrumY) {
               flags |= kPkgFlagSpectrumY;
          }
          if (cfg.includeSpectrumZ) {
               flags |= kPkgFlagSpectrumZ;
          }
          if (cfg.connectionEnabled) {
               flags |= kPkgFlagConnectionEnabled;
          }
          if (cfg.metadataEnabled) {
               flags |= kPkgFlagMetadataEnabled;
          }
          if (cfg.includeMetaFirmware) {
               flags |= kPkgFlagMetaFirmware;
          }
          if (cfg.includeMetaSensor) {
               flags |= kPkgFlagMetaSensor;
          }
          if (cfg.includeMetaSite) {
               flags |= kPkgFlagMetaSite;
          }
          if (cfg.includeMetaZone) {
               flags |= kPkgFlagMetaZone;
          }
          if (cfg.includeMetaUuid) {
               flags |= kPkgFlagMetaUuid;
          }
          if (cfg.includeMetaDeviceId) {
               flags |= kPkgFlagMetaDeviceId;
          }
          return flags;
     }

     DataPackagesConfig dataPackagesConfigFromFlags(
         uint32_t flags,
         uint32_t telemetryIntervalMs,
         uint32_t connectionIntervalMs,
         uint32_t metadataIntervalMs) {
          DataPackagesConfig cfg;
          cfg.telemetryEnabled = (flags & kPkgFlagTelemetryEnabled) != 0;
          cfg.includeVibration = (flags & kPkgFlagVibration) != 0;
          cfg.includeTemperature = (flags & kPkgFlagTemperature) != 0;
          cfg.includeAx = (flags & kPkgFlagAx) != 0;
          cfg.includeAy = (flags & kPkgFlagAy) != 0;
          cfg.includeAz = (flags & kPkgFlagAz) != 0;
          cfg.includeSignal = (flags & kPkgFlagSignal) != 0;
          cfg.includeSpectrumX = (flags & kPkgFlagSpectrumX) != 0;
          cfg.includeSpectrumY = (flags & kPkgFlagSpectrumY) != 0;
          cfg.includeSpectrumZ = (flags & kPkgFlagSpectrumZ) != 0;
          cfg.connectionEnabled = (flags & kPkgFlagConnectionEnabled) != 0;
          cfg.metadataEnabled = (flags & kPkgFlagMetadataEnabled) != 0;
          cfg.includeMetaFirmware = (flags & kPkgFlagMetaFirmware) != 0;
          cfg.includeMetaSensor = (flags & kPkgFlagMetaSensor) != 0;
          cfg.includeMetaSite = (flags & kPkgFlagMetaSite) != 0;
          cfg.includeMetaZone = (flags & kPkgFlagMetaZone) != 0;
          cfg.includeMetaUuid = (flags & kPkgFlagMetaUuid) != 0;
          cfg.includeMetaDeviceId = (flags & kPkgFlagMetaDeviceId) != 0;
          cfg.telemetryIntervalMs = sanitizeTelemetryIntervalMs(telemetryIntervalMs);
          cfg.connectionIntervalMs = sanitizeTelemetryIntervalMs(connectionIntervalMs);
          cfg.metadataIntervalMs = sanitizeTelemetryIntervalMs(metadataIntervalMs);
          if (!hasAnyTelemetryField(cfg)) {
               cfg.includeVibration = true;
          }
          if (!hasAnyMetadataField(cfg)) {
               cfg.includeMetaFirmware = true;
          }
          if (!cfg.telemetryEnabled && !cfg.connectionEnabled && !cfg.metadataEnabled) {
               cfg.telemetryEnabled = true;
          }
          return cfg;
     }

     bool socketEmitEvent(const String& eventName, const String& payloadJson);
     bool socketEmitBinaryEvent(const String& eventName, const String& payloadJson, const uint8_t* binaryData, size_t binaryLen);
     void appendInt16ArrayJson(String& json, const int16_t* data, size_t len, size_t step);
     void appendUint16ArrayJson(String& json, const uint16_t* data, size_t len);
     uint16_t quantizeSpectrumMagnitude(float magnitudeMps2);
     float computeVelocityRmsMmsFromSamples(const int16_t* samples,
                                            size_t count,
                                            float meanRaw,
                                            float axisGain,
                                            float sampleRateHz,
                                            float minHz = kVelocityRmsBandMinHz,
                                            float maxHz = kVelocityRmsBandMaxHz);

     bool canSendSocketPayload(size_t payloadBytes, const char* packetLabel) {
          if (payloadBytes > kSocketTelemetryPayloadHardLimitBytes) {
               const uint32_t now = millis();
               if (now - lastSocketTelemetryDropLogMs >= kSocketTelemetryDropLogIntervalMs) {
                    lastSocketTelemetryDropLogMs = now;
                    logPrintf(
                        "[SIO] %s dropped: payload_limit (actual=%u bytes, freeHeap=%lu)\n",
                        packetLabel,
                        static_cast<unsigned>(payloadBytes),
                        static_cast<unsigned long>(ESP.getFreeHeap()));
                }
               return false;
          }
          return true;
     }

     void resetSocketSpectrumTransfer() {
#if ENABLE_SOCKET_IO
          socketSpectrumTransferActive = false;
          socketSpectrumFrameSeq = 0;
          socketSpectrumSampleRateHz = 0.0f;
          socketSpectrumBinHz = 0.0f;
          socketSpectrumMeanXRaw = 0.0f;
          socketSpectrumMeanYRaw = 0.0f;
          socketSpectrumMeanZRaw = 0.0f;
          socketSpectrumAxisIndex = 0;
          socketSpectrumDeviceId = String();
          socketSpectrumTelemetryUuid = String();
#endif
     }

     bool computeFftSpectrumMagnitudes(
         const int16_t* samples,
         size_t count,
         float meanRaw,
         float axisGain,
         uint16_t* magnitudesOut,
         size_t bins) {
#if !ENABLE_SOCKET_IO
          (void)samples;
          (void)count;
          (void)meanRaw;
          (void)axisGain;
          (void)magnitudesOut;
          (void)bins;
          return false;
#else
          if (samples == nullptr || magnitudesOut == nullptr || count < 8 || bins == 0 || (count & (count - 1)) != 0) {
               return false;
          }

          float windowSum = 0.0f;
          for (size_t i = 0; i < count; ++i) {
               const float window = 0.5f - 0.5f * cosf((kTwoPi * static_cast<float>(i)) / static_cast<float>(count - 1));
               socketSpectrumFftReal[i] =
                   ((static_cast<float>(samples[i]) - meanRaw) * (kGravityMps2 / kLsbPerG) * axisGain) * window;
               socketSpectrumFftImag[i] = 0.0f;
               windowSum += window;
               if ((i & 0x7Fu) == 0x7Fu) {
                    cooperativeYield();
               }
          }

          size_t j = 0;
          for (size_t i = 1; i < count; ++i) {
               size_t bit = count >> 1;
               while (j & bit) {
                    j ^= bit;
                    bit >>= 1;
               }
               j ^= bit;
               if (i < j) {
                    const float tr = socketSpectrumFftReal[i];
                    const float ti = socketSpectrumFftImag[i];
                    socketSpectrumFftReal[i] = socketSpectrumFftReal[j];
                    socketSpectrumFftImag[i] = socketSpectrumFftImag[j];
                    socketSpectrumFftReal[j] = tr;
                    socketSpectrumFftImag[j] = ti;
               }
               if ((i & 0xFFu) == 0xFFu) {
                    cooperativeYield();
               }
          }

          for (size_t len = 2; len <= count; len <<= 1) {
               const float angle = -kTwoPi / static_cast<float>(len);
               const float wLenRe = cosf(angle);
               const float wLenIm = sinf(angle);
               const size_t half = len >> 1;

               for (size_t start = 0; start < count; start += len) {
                    float wRe = 1.0f;
                    float wIm = 0.0f;

                    for (size_t k = 0; k < half; ++k) {
                         const size_t evenIndex = start + k;
                         const size_t oddIndex = evenIndex + half;
                         const float tre =
                             socketSpectrumFftReal[oddIndex] * wRe - socketSpectrumFftImag[oddIndex] * wIm;
                         const float tim =
                             socketSpectrumFftReal[oddIndex] * wIm + socketSpectrumFftImag[oddIndex] * wRe;

                         socketSpectrumFftReal[oddIndex] = socketSpectrumFftReal[evenIndex] - tre;
                         socketSpectrumFftImag[oddIndex] = socketSpectrumFftImag[evenIndex] - tim;
                         socketSpectrumFftReal[evenIndex] += tre;
                         socketSpectrumFftImag[evenIndex] += tim;

                         const float nextWRe = wRe * wLenRe - wIm * wLenIm;
                         wIm = wRe * wLenIm + wIm * wLenRe;
                         wRe = nextWRe;
                    }
               }
               cooperativeYield();
          }

          const size_t availablePositiveBins = count / 2;
          const size_t binsToCopy = min(bins, availablePositiveBins);
          const float scale = 2.0f / ((windowSum > 1.0f) ? windowSum : 1.0f);
          for (size_t i = 1; i <= binsToCopy; ++i) {
               const float magnitudePeakMps2 = hypotf(socketSpectrumFftReal[i], socketSpectrumFftImag[i]) * scale;
               magnitudesOut[i - 1] = quantizeSpectrumMagnitude(magnitudePeakMps2 * 0.70710678118f);
               if ((i & 0x7Fu) == 0x7Fu) {
                    cooperativeYield();
               }
          }
          for (size_t i = binsToCopy; i < bins; ++i) {
               magnitudesOut[i] = 0;
          }
          return true;
#endif
     }

     uint16_t quantizeSpectrumMagnitude(float magnitudeMps2) {
          if (!(magnitudeMps2 > 0.0f)) {
               return 0;
          }
          const float scaled = magnitudeMps2 * kSocketSpectrumValueScale;
          if (scaled >= 65535.0f) {
               return 65535u;
          }
          return static_cast<uint16_t>(lroundf(scaled));
     }

     float computeVelocityRmsMmsFromSamples(const int16_t* samples,
                                            size_t count,
                                            float meanRaw,
                                            float axisGain,
                                            float sampleRateHz,
                                            float minHz,
                                            float maxHz) {
#if !ENABLE_SOCKET_IO
          (void)samples;
          (void)count;
          (void)meanRaw;
          (void)axisGain;
          (void)sampleRateHz;
          (void)minHz;
          (void)maxHz;
          return 0.0f;
#else
          if (samples == nullptr || count < 8 || (count & (count - 1)) != 0 || sampleRateHz <= 0.0f) {
               return 0.0f;
          }

          float windowSum = 0.0f;
          const float scaleMps2PerLsb = (kGravityMps2 / kLsbPerG) * axisGain;
          for (size_t i = 0; i < count; ++i) {
               const float window = 0.5f - 0.5f * cosf((kTwoPi * static_cast<float>(i)) / static_cast<float>(count - 1));
               socketSpectrumFftReal[i] = (static_cast<float>(samples[i]) - meanRaw) * scaleMps2PerLsb * window;
               socketSpectrumFftImag[i] = 0.0f;
               windowSum += window;
               if ((i & 0x7Fu) == 0x7Fu) {
                    cooperativeYield();
               }
          }

          size_t j = 0;
          for (size_t i = 1; i < count; ++i) {
               size_t bit = count >> 1;
               while (j & bit) {
                    j ^= bit;
                    bit >>= 1;
               }
               j ^= bit;
               if (i < j) {
                    const float tr = socketSpectrumFftReal[i];
                    const float ti = socketSpectrumFftImag[i];
                    socketSpectrumFftReal[i] = socketSpectrumFftReal[j];
                    socketSpectrumFftImag[i] = socketSpectrumFftImag[j];
                    socketSpectrumFftReal[j] = tr;
                    socketSpectrumFftImag[j] = ti;
               }
               if ((i & 0xFFu) == 0xFFu) {
                    cooperativeYield();
               }
          }

          for (size_t len = 2; len <= count; len <<= 1) {
               const float angle = -kTwoPi / static_cast<float>(len);
               const float wLenRe = cosf(angle);
               const float wLenIm = sinf(angle);
               const size_t half = len >> 1;
               for (size_t start = 0; start < count; start += len) {
                    float wRe = 1.0f;
                    float wIm = 0.0f;
                    for (size_t k = 0; k < half; ++k) {
                         const size_t evenIndex = start + k;
                         const size_t oddIndex = evenIndex + half;
                         const float tre = socketSpectrumFftReal[oddIndex] * wRe - socketSpectrumFftImag[oddIndex] * wIm;
                         const float tim = socketSpectrumFftReal[oddIndex] * wIm + socketSpectrumFftImag[oddIndex] * wRe;
                         socketSpectrumFftReal[oddIndex] = socketSpectrumFftReal[evenIndex] - tre;
                         socketSpectrumFftImag[oddIndex] = socketSpectrumFftImag[evenIndex] - tim;
                         socketSpectrumFftReal[evenIndex] += tre;
                         socketSpectrumFftImag[evenIndex] += tim;
                         const float nextWRe = wRe * wLenRe - wIm * wLenIm;
                         wIm = wRe * wLenIm + wIm * wLenRe;
                         wRe = nextWRe;
                    }
               }
               cooperativeYield();
          }

          const float scale = 2.0f / ((windowSum > 1.0f) ? windowSum : 1.0f);
          const float binHz = sampleRateHz / static_cast<float>(count);
          const float effectiveMaxHz = min(maxHz, 0.45f * sampleRateHz);
          float sumSquares = 0.0f;
          for (size_t i = 1; i <= count / 2; ++i) {
               const float freqHz = binHz * static_cast<float>(i);
               if (freqHz < minHz || freqHz > effectiveMaxHz) {
                    continue;
               }
               const float accelRmsMps2 = hypotf(socketSpectrumFftReal[i], socketSpectrumFftImag[i]) * scale * 0.70710678118f;
               const float velocityRmsMps = accelRmsMps2 / (kTwoPi * freqHz);
               sumSquares += velocityRmsMps * velocityRmsMps;
          }
          return sqrtf(sumSquares) * 1000.0f;
#endif
     }

     float computeDisplacementRmsUmFromSamples(const int16_t* samples,
                                               size_t count,
                                               float meanRaw,
                                               float axisGain,
                                               float sampleRateHz,
                                               float minHz = kDisplacementRmsBandMinHz,
                                               float maxHz = kDisplacementRmsBandMaxHz) {
#if !ENABLE_SOCKET_IO
          (void)samples;
          (void)count;
          (void)meanRaw;
          (void)axisGain;
          (void)sampleRateHz;
          (void)minHz;
          (void)maxHz;
          return 0.0f;
#else
          if (samples == nullptr || count < 8 || (count & (count - 1)) != 0 || sampleRateHz <= 0.0f) {
               return 0.0f;
          }

          float windowSum = 0.0f;
          for (size_t i = 0; i < count; ++i) {
               const float window = 0.5f - 0.5f * cosf((kTwoPi * static_cast<float>(i)) / static_cast<float>(count - 1));
               socketSpectrumFftReal[i] =
                   ((static_cast<float>(samples[i]) - meanRaw) * (kGravityMps2 / kLsbPerG) * axisGain) * window;
               socketSpectrumFftImag[i] = 0.0f;
               windowSum += window;
          }

          size_t j = 0;
          for (size_t i = 1; i < count; ++i) {
               size_t bit = count >> 1;
               while (j & bit) {
                    j ^= bit;
                    bit >>= 1;
               }
               j ^= bit;
               if (i < j) {
                    const float tr = socketSpectrumFftReal[i];
                    const float ti = socketSpectrumFftImag[i];
                    socketSpectrumFftReal[i] = socketSpectrumFftReal[j];
                    socketSpectrumFftImag[i] = socketSpectrumFftImag[j];
                    socketSpectrumFftReal[j] = tr;
                    socketSpectrumFftImag[j] = ti;
               }
          }

          for (size_t len = 2; len <= count; len <<= 1) {
               const float angle = -kTwoPi / static_cast<float>(len);
               const float wLenRe = cosf(angle);
               const float wLenIm = sinf(angle);
               const size_t half = len >> 1;
               for (size_t start = 0; start < count; start += len) {
                    float wRe = 1.0f;
                    float wIm = 0.0f;
                    for (size_t k = 0; k < half; ++k) {
                         const size_t evenIndex = start + k;
                         const size_t oddIndex = evenIndex + half;
                         const float tre = socketSpectrumFftReal[oddIndex] * wRe - socketSpectrumFftImag[oddIndex] * wIm;
                         const float tim = socketSpectrumFftReal[oddIndex] * wIm + socketSpectrumFftImag[oddIndex] * wRe;
                         socketSpectrumFftReal[oddIndex] = socketSpectrumFftReal[evenIndex] - tre;
                         socketSpectrumFftImag[oddIndex] = socketSpectrumFftImag[evenIndex] - tim;
                         socketSpectrumFftReal[evenIndex] += tre;
                         socketSpectrumFftImag[evenIndex] += tim;
                         const float nextWRe = wRe * wLenRe - wIm * wLenIm;
                         wIm = wRe * wLenIm + wIm * wLenRe;
                         wRe = nextWRe;
                    }
               }
          }

          const float scale = 2.0f / ((windowSum > 1.0f) ? windowSum : 1.0f);
          const float binHz = sampleRateHz / static_cast<float>(count);
          float sumSquares = 0.0f;
          for (size_t i = 1; i <= count / 2; ++i) {
               const float freqHz = binHz * static_cast<float>(i);
               if (freqHz < minHz || freqHz > maxHz) {
                    continue;
               }
               const float accelRmsMps2 = hypotf(socketSpectrumFftReal[i], socketSpectrumFftImag[i]) * scale * 0.70710678118f;
               const float omega = kTwoPi * freqHz;
               const float dispM = accelRmsMps2 / (omega * omega);
               sumSquares += dispM * dispM;
          }
          return sqrtf(sumSquares) * 1000000.0f;
#endif
     }

     const char* socketSpectrumEventName(uint8_t axisIndex) {
          switch (axisIndex) {
               case 0:
                    return "device:telemetry:xspectrum";
               case 1:
                    return "device:telemetry:yspectrum";
               case 2:
                    return "device:telemetry:zspectrum";
               default:
                    return nullptr;
          }
     }

     const char* socketSpectrumFieldName(uint8_t axisIndex) {
          switch (axisIndex) {
               case 0:
                    return "x_spectrum";
               case 1:
                    return "y_spectrum";
               case 2:
                    return "z_spectrum";
               default:
                    return nullptr;
          }
     }

     const int16_t* socketSpectrumAxisData(uint8_t axisIndex) {
          switch (axisIndex) {
               case 0:
                    return frameXBuf;
               case 1:
                    return frameYBuf;
               case 2:
                    return frameZBuf;
               default:
                    return nullptr;
          }
     }

     float socketSpectrumAxisMean(uint8_t axisIndex) {
          switch (axisIndex) {
               case 0:
                    return socketSpectrumMeanXRaw;
               case 1:
                    return socketSpectrumMeanYRaw;
               case 2:
                    return socketSpectrumMeanZRaw;
               default:
                    return 0.0f;
          }
     }

     bool socketSpectrumAxisEnabled(uint8_t axisIndex, const DataPackagesConfig& config) {
          switch (axisIndex) {
               case 0:
                    return config.includeSpectrumX;
               case 1:
                    return config.includeSpectrumY;
               case 2:
                    return config.includeSpectrumZ;
               default:
                    return false;
          }
     }

     bool prepareSocketSpectrumTransfer(const String& deviceId,
                                        String* telemetryUuidUsed = nullptr,
                                        uint32_t* frameSeqUsed = nullptr) {
#if ENABLE_SOCKET_IO
          if (socketSpectrumTransferActive && socketSpectrumFrameSeq != 0) {
               return false;
          }

          float sampleRateHz = 0.0f;
          float meanXRaw = 0.0f;
          float meanYRaw = 0.0f;
          float meanZRaw = 0.0f;
          uint32_t frameSeq = 0;
          char telemetryUuidText[37] = {0};

          {
               StateLock lock;
               if (!hasAnySpectrumField(dataPackagesConfig)) {
                    return false;
               }
               if (!latestFrameAvailable || frameFsHz <= 0.0f) {
                    return false;
               }

               frameSeq = latestFrameSeq;
               if (frameSeq == 0 || frameSeq == lastSpectrumFrameSeqSent) {
                    return false;
               }

               buildTelemetryUuid(frameSeq, telemetryUuidText, sizeof(telemetryUuidText));
               sampleRateHz = frameFsHz;
               for (size_t i = 0; i < FFT_SIZE; ++i) {
                    meanXRaw += static_cast<float>(frameXBuf[i]);
                    meanYRaw += static_cast<float>(frameYBuf[i]);
                    meanZRaw += static_cast<float>(frameZBuf[i]);
               }

               meanXRaw /= static_cast<float>(FFT_SIZE);
               meanYRaw /= static_cast<float>(FFT_SIZE);
               meanZRaw /= static_cast<float>(FFT_SIZE);

               resetSocketSpectrumTransfer();
               socketSpectrumTransferActive = true;
               socketSpectrumFrameSeq = frameSeq;
               socketSpectrumSampleRateHz = sampleRateHz;
               socketSpectrumBinHz = sampleRateHz / static_cast<float>(FFT_SIZE);
               socketSpectrumMeanXRaw = meanXRaw;
               socketSpectrumMeanYRaw = meanYRaw;
               socketSpectrumMeanZRaw = meanZRaw;
               socketSpectrumAxisIndex = 0;
               socketSpectrumDeviceId = deviceId;
               socketSpectrumTelemetryUuid = String(telemetryUuidText);
          }

          if (frameSeqUsed != nullptr) {
               *frameSeqUsed = frameSeq;
          }
          if (telemetryUuidUsed != nullptr) {
               *telemetryUuidUsed = socketSpectrumTelemetryUuid;
          }

          return true;
#else
          (void)deviceId;
          (void)telemetryUuidUsed;
          (void)frameSeqUsed;
          return false;
#endif
     }

     String buildSocketSpectrumAxisPayload(uint8_t axisIndex,
                                           const String& deviceId,
                                           const String& telemetryUuid,
                                           float sampleRateHz,
                                           float binHz) {
          const char* fieldName = socketSpectrumFieldName(axisIndex);
          if (fieldName == nullptr) {
               return String();
          }

          const String escapedDeviceId = jsonEscape(deviceId);
          const String escapedTelemetryUuid = jsonEscape(telemetryUuid);
          static char payload[640];
          const int written = snprintf(
              payload,
              sizeof(payload),
              "{\"deviceId\":\"%s\",\"uuid\":\"%s\",\"telemetryUuid\":\"%s\",\"telemetry_uuid\":\"%s\",\"source_sample_count\":%u,\"sample_rate_hz\":%.2f,\"actual_sample_rate_hz\":%.2f,\"bin_count\":%u,\"bin_hz\":%.6f,\"value_scale\":%.2f,\"magnitude_unit\":\"m/s2 RMS\",\"data_format\":\"u16le\",\"byte_length\":%u,\"axis\":\"%c\",\"data\":{\"_placeholder\":true,\"num\":0}}",
              escapedDeviceId.c_str(),
              deviceUuidText,
              escapedTelemetryUuid.c_str(),
              escapedTelemetryUuid.c_str(),
              static_cast<unsigned>(FFT_SIZE),
              sampleRateHz,
              sampleRateHz,
              static_cast<unsigned>(kSocketSpectrumBinCount),
              binHz,
              kSocketSpectrumValueScale,
              static_cast<unsigned>(kSocketSpectrumBinCount * sizeof(uint16_t)),
              fieldName[0]);
          if (written <= 0 || static_cast<size_t>(written) >= sizeof(payload)) {
               logPrintf("[SIO] Spectrum payload skipped: header_truncated (axis=%c, freeHeap=%lu)\n",
                         fieldName[0],
                         static_cast<unsigned long>(ESP.getFreeHeap()));
               return String();
          }
          return String(payload);
     }

     bool processSocketSpectrumTransfer() {
          if (!kEnableSocketIo || !socketConnected) {
               return false;
          }
#if !ENABLE_SOCKET_IO
          return false;
#else
          if (!socketSpectrumTransferActive || socketSpectrumFrameSeq == 0 || socketSpectrumSampleRateHz <= 0.0f) {
               return false;
          }

          DataPackagesConfig configSnapshot;
          {
               StateLock lock;
               configSnapshot = dataPackagesConfig;
          }

          while (socketSpectrumAxisIndex < kSocketSpectrumAxisCount &&
                 !socketSpectrumAxisEnabled(socketSpectrumAxisIndex, configSnapshot)) {
               ++socketSpectrumAxisIndex;
          }

          if (socketSpectrumAxisIndex >= kSocketSpectrumAxisCount) {
               lastSpectrumFrameSeqSent = socketSpectrumFrameSeq;
               logPrintln("[SIO] Spectrum sent.");
               resetSocketSpectrumTransfer();
               return true;
          }

          const int16_t* axisData = socketSpectrumAxisData(socketSpectrumAxisIndex);
          const float meanRaw = socketSpectrumAxisMean(socketSpectrumAxisIndex);
          if (axisData == nullptr) {
               resetSocketSpectrumTransfer();
               return false;
          }

          const float axisGain = (socketSpectrumAxisIndex == 0) ? kAdxlGainX : ((socketSpectrumAxisIndex == 1) ? kAdxlGainY : kAdxlGainZ);
          if (!computeFftSpectrumMagnitudes(axisData, FFT_SIZE, meanRaw, axisGain, socketSpectrumAxisValues, kSocketSpectrumBinCount)) {
               resetSocketSpectrumTransfer();
               return false;
          }

          const char* eventName = socketSpectrumEventName(socketSpectrumAxisIndex);
          if (eventName == nullptr) {
               resetSocketSpectrumTransfer();
               return false;
          }

          if (!canSendSocketPayload(0, eventName)) {
               resetSocketSpectrumTransfer();
               return false;
          }

          const String payload = buildSocketSpectrumAxisPayload(
              socketSpectrumAxisIndex,
              socketSpectrumDeviceId,
              socketSpectrumTelemetryUuid,
              socketSpectrumSampleRateHz,
              socketSpectrumBinHz);
          if (payload.isEmpty()) {
               resetSocketSpectrumTransfer();
               return false;
          }
          if (!canSendSocketPayload(payload.length(), eventName)) {
               resetSocketSpectrumTransfer();
               return false;
          }
          if (!socketEmitBinaryEvent(
                  eventName,
                  payload,
                  reinterpret_cast<const uint8_t*>(socketSpectrumAxisValues),
                  kSocketSpectrumBinCount * sizeof(uint16_t))) {
               resetSocketSpectrumTransfer();
               return false;
          }

          ++socketSpectrumAxisIndex;
          return true;
#endif
     }

     bool socketEmitEvent(const String& eventName, const String& payloadJson) {
          if (!kEnableSocketIo) {
               return false;
          }
          static char smallEvent[1024];
          const size_t eventBytes = payloadJson.length() + eventName.length() + 8;
          String event;
          if (eventBytes < sizeof(smallEvent)) {
               const int written = snprintf(
                   smallEvent,
                   sizeof(smallEvent),
                   "[\"%s\",%s]",
                   eventName.c_str(),
                   payloadJson.c_str());
               if (written <= 0 || static_cast<size_t>(written) >= sizeof(smallEvent)) {
                    logPrintf(
                        "[SIO] Event send skipped: header_truncated (%s, payload=%u, freeHeap=%lu)\n",
                        eventName.c_str(),
                        static_cast<unsigned>(payloadJson.length()),
                        static_cast<unsigned long>(ESP.getFreeHeap()));
                    return false;
               }
               event = String(smallEvent);
          } else {
               if (!event.reserve(eventBytes)) {
                    logPrintf(
                        "[SIO] Event send skipped: reserve_failed (%s, payload=%u, freeHeap=%lu)\n",
                        eventName.c_str(),
                        static_cast<unsigned>(payloadJson.length()),
                        static_cast<unsigned long>(ESP.getFreeHeap()));
                    return false;
               }
               event = "[\"";
               event += eventName;
               event += "\",";
               event += payloadJson;
               event += "]";
          }
          const bool ok = socketIO.sendEVENT(event);
          if (!ok) {
               logPrintf(
                   "[SIO] Event send failed: %s (%u bytes, freeHeap=%lu)\n",
                   eventName.c_str(),
                   static_cast<unsigned>(payloadJson.length()),
                   static_cast<unsigned long>(ESP.getFreeHeap()));
          } else {
               triggerHeartbeatLedPulse(kSocketSendPulseDurationMs);
          }
          return ok;
     }

     bool socketEmitBinaryEvent(const String& eventName, const String& payloadJson, const uint8_t* binaryData, size_t binaryLen) {
          if (!kEnableSocketIo || binaryData == nullptr || binaryLen == 0) {
               return false;
          }

          static char event[768];
          const int eventLen = snprintf(
              event,
              sizeof(event),
              "1-[\"%s\",%s]",
              eventName.c_str(),
              payloadJson.c_str());
          if (eventLen <= 0 || static_cast<size_t>(eventLen) >= sizeof(event)) {
               logPrintf(
                   "[SIO] Binary event skipped: header_truncated (%s, payload=%u, freeHeap=%lu)\n",
                   eventName.c_str(),
                   static_cast<unsigned>(payloadJson.length()),
                   static_cast<unsigned long>(ESP.getFreeHeap()));
               return false;
          }

          if (!socketIO.send(sIOtype_BINARY_EVENT, event)) {
               logPrintf(
                   "[SIO] Binary header send failed: %s (payload=%u, freeHeap=%lu)\n",
                   eventName.c_str(),
                   static_cast<unsigned>(payloadJson.length()),
                   static_cast<unsigned long>(ESP.getFreeHeap()));
               return false;
          }

          if (!socketIO.sendBIN(binaryData, binaryLen)) {
               logPrintf(
                   "[SIO] Binary attachment send failed: %s (%u bytes, freeHeap=%lu)\n",
                   eventName.c_str(),
                   static_cast<unsigned>(binaryLen),
                   static_cast<unsigned long>(ESP.getFreeHeap()));
               return false;
          }
          triggerHeartbeatLedPulse(kSocketSendPulseDurationMs);
          return true;
     }

     void emitSocketConnectionPackage() {
          if (!kEnableSocketIo) {
               return;
          }
          const bool staConnected = WiFi.status() == WL_CONNECTED;
          const int signal = staConnected ? WiFi.RSSI() : -127;
          const unsigned long uptimeSec = (millis() - bootMs) / 1000UL;
          char payload[180];
          snprintf(
              payload,
              sizeof(payload),
              "{\"socketConnected\":true,\"staConnected\":%s,\"signal\":%d,\"uptimeSec\":%lu}",
              staConnected ? "true" : "false",
              signal,
              uptimeSec);
          const bool sent = socketEmitEvent("device:heartbeat", String(payload));
          if (sent) {
               logPrintln("[SIO] Heartbeat sent.");
          }
     }

     void emitSocketCommandAck(const String& commandId, const char* status = nullptr, const char* detail = nullptr) {
          if (!kEnableSocketIo) {
               return;
          }
          if (commandId.isEmpty()) {
               return;
          }
          String deviceIdSnapshot;
          String firmwareVersionSnapshot;
          {
               StateLock lock;
               deviceIdSnapshot = socketDeviceId;
               firmwareVersionSnapshot = metadataFirmwareVersion;
          }

          String payload = "{\"commandId\":\"";
          payload += jsonEscape(commandId);
          payload += "\"";
          if (status != nullptr && status[0] != '\0') {
               payload += ",\"status\":\"";
               payload += jsonEscape(String(status));
               payload += "\"";
          }
          if (detail != nullptr && detail[0] != '\0') {
               payload += ",\"detail\":\"";
               payload += jsonEscape(String(detail));
               payload += "\"";
          }
          payload += ",\"deviceId\":\"";
          payload += jsonEscape(deviceIdSnapshot);
          payload += "\",\"uuid\":\"";
          payload += jsonEscape(String(deviceUuidText));
          payload += "\",\"version_firmware\":\"";
          payload += jsonEscape(firmwareVersionSnapshot);
          payload += "\"}";
          socketEmitEvent("device:command:ack", payload);
     }

     uint32_t socketOtaAckCommandHash(const String& commandId) {
          const char* raw = commandId.c_str();
          const size_t len = commandId.length();
          uint32_t hash = 2166136261u;
          if (raw != nullptr && len > 0) {
               hash = fnv1a32Update(hash, reinterpret_cast<const uint8_t*>(raw), len);
          }
          return (hash == 0) ? 1u : hash;
     }

     bool markSocketOtaTerminalAckEmitted(const String& commandId) {
          if (commandId.isEmpty()) {
               return false;
          }
          const uint32_t hash = socketOtaAckCommandHash(commandId);
          StateLock lock;
          for (size_t i = 0; i < socketOtaAckHistoryCount; ++i) {
               if (socketOtaAckHistoryHashes[i] == hash) {
                    return false;
               }
          }
          if (socketOtaAckHistoryCount < kSocketOtaAckHistorySize) {
               socketOtaAckHistoryHashes[socketOtaAckHistoryCount++] = hash;
          } else {
               socketOtaAckHistoryHashes[socketOtaAckHistoryHead] = hash;
               socketOtaAckHistoryHead = (socketOtaAckHistoryHead + 1) % kSocketOtaAckHistorySize;
          }
          return true;
     }

     void emitSocketOtaTerminalAck(const String& commandId, const char* status, const char* detail) {
          if (!markSocketOtaTerminalAckEmitted(commandId)) {
               logPrintf("[SIO] OTA terminal ack skipped (duplicate commandId): %s\n", commandId.c_str());
               return;
          }
          emitSocketCommandAck(commandId, status, detail);
     }

     bool isSocketOtaCommandType(const String& rawType) {
          String type = rawType;
          type.trim();
          type.toLowerCase();
          return type == "ota" || type == "ota_from_url";
     }

     bool matchesSocketCommandTarget(const String& targetDeviceId, const String& targetUuid) {
          String localDeviceId;
          {
               StateLock lock;
               localDeviceId = socketDeviceId;
          }
          const String localUuid = String(deviceUuidText);
          if (!targetDeviceId.isEmpty() && targetDeviceId != localDeviceId) {
               return false;
          }
          if (!targetUuid.isEmpty() && targetUuid != localUuid) {
               return false;
          }
          return true;
     }

     bool queueSocketOtaCommand(const String& commandId, const String& otaUrl, const String& targetVersion) {
          if (otaUrl.isEmpty()) {
               return false;
          }
          StateLock lock;
          if (otaInProgress || socketOtaCommandPending) {
               return false;
          }
          strncpy(socketPendingOtaCommandId, commandId.c_str(), sizeof(socketPendingOtaCommandId) - 1);
          socketPendingOtaCommandId[sizeof(socketPendingOtaCommandId) - 1] = '\0';
          strncpy(socketPendingOtaUrl, otaUrl.c_str(), sizeof(socketPendingOtaUrl) - 1);
          socketPendingOtaUrl[sizeof(socketPendingOtaUrl) - 1] = '\0';
          strncpy(socketPendingOtaTargetVersion, targetVersion.c_str(), sizeof(socketPendingOtaTargetVersion) - 1);
          socketPendingOtaTargetVersion[sizeof(socketPendingOtaTargetVersion) - 1] = '\0';
          socketOtaCommandPending = true;
          return true;
     }

     bool popSocketOtaCommand(String& commandId, String& otaUrl, String& targetVersion) {
          StateLock lock;
          if (!socketOtaCommandPending) {
               return false;
          }
          commandId = String(socketPendingOtaCommandId);
          otaUrl = String(socketPendingOtaUrl);
          targetVersion = String(socketPendingOtaTargetVersion);
          socketOtaCommandPending = false;
          socketPendingOtaCommandId[0] = '\0';
          socketPendingOtaUrl[0] = '\0';
          socketPendingOtaTargetVersion[0] = '\0';
          return true;
     }

     void setSocketOtaErrorText(const char* message) {
          strncpy(otaLastError, message, sizeof(otaLastError) - 1);
          otaLastError[sizeof(otaLastError) - 1] = '\0';
     }

     void setSocketOtaStateFailure(const char* errorCode) {
          StateLock lock;
          otaInProgress = false;
          otaHasResult = true;
          otaLastSuccess = false;
          otaEndMs = millis();
          otaRebootPending = false;
          otaRebootAtMs = 0;
          setSocketOtaErrorText(errorCode);
     }

     bool runSocketOtaUpdate(const String& commandId, const String& otaUrl, const String& targetVersion) {
          if (WiFi.status() != WL_CONNECTED) {
               setSocketOtaStateFailure("wifi_disconnected");
               emitSocketOtaTerminalAck(commandId, "failed", "wifi_disconnected");
               return false;
          }

          String currentVersion;
          {
               StateLock lock;
               currentVersion = metadataFirmwareVersion;
          }
          if (!targetVersion.isEmpty() && targetVersion == currentVersion) {
               emitSocketOtaTerminalAck(commandId, "skipped", "version_already_current");
               return true;
          }

          {
               StateLock lock;
               otaInProgress = true;
               otaHasResult = false;
               otaLastSuccess = false;
               otaRebootPending = false;
               otaStartMs = millis();
               otaEndMs = 0;
               otaRebootAtMs = 0;
               otaBytesReceived = 0;
               otaTotalBytes = 0;
               otaLastError[0] = '\0';
               captureRequested = false;
               calibrationRequested = false;
               socketCommandAckPending = false;
               socketPendingCommandId[0] = '\0';
          }

          const bool useTls = otaUrl.startsWith("https://");
          String otaUrlLower = otaUrl;
          otaUrlLower.toLowerCase();
          if (otaUrlLower.indexOf("://localhost") >= 0 ||
              otaUrlLower.indexOf("://127.0.0.1") >= 0 ||
              otaUrlLower.indexOf("://[::1]") >= 0) {
               setSocketOtaStateFailure("ota_url_unreachable_from_device");
               emitSocketOtaTerminalAck(commandId, "failed", "ota_url_unreachable_from_device");
               return false;
          }
          HTTPClient http;
          WiFiClient plainClient;
          std::unique_ptr<BearSSL::WiFiClientSecure> secureClient;
          bool beginOk = false;
          if (useTls) {
               secureClient.reset(new (std::nothrow) BearSSL::WiFiClientSecure());
               if (!secureClient) {
                    setSocketOtaStateFailure("ota_tls_client_alloc_failed");
                    emitSocketOtaTerminalAck(commandId, "failed", "ota_tls_client_alloc_failed");
                    return false;
               }
               secureClient->setInsecure();
               beginOk = http.begin(*secureClient, otaUrl);
          } else {
               beginOk = http.begin(plainClient, otaUrl);
          }
          if (!beginOk) {
               setSocketOtaStateFailure("ota_http_begin_failed");
               emitSocketOtaTerminalAck(commandId, "failed", "ota_http_begin_failed");
               return false;
          }
          const int httpCode = http.GET();
          if (httpCode != HTTP_CODE_OK) {
               http.end();
               char httpError[32];
               snprintf(httpError, sizeof(httpError), "ota_http_%d", httpCode);
               setSocketOtaStateFailure(httpError);
               emitSocketOtaTerminalAck(commandId, "failed", httpError);
               return false;
          }

          const int totalBytes = http.getSize();
          {
               StateLock lock;
               otaTotalBytes = totalBytes > 0 ? static_cast<uint32_t>(totalBytes) : 0;
          }

          const uint32_t maxSketchSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
          if (!Update.begin(maxSketchSpace)) {
               http.end();
               setSocketOtaStateFailure("update_begin_failed");
               emitSocketOtaTerminalAck(commandId, "failed", "update_begin_failed");
               return false;
          }
          WiFiClient* stream = http.getStreamPtr();
          if (stream == nullptr) {
               Update.end(false);
               http.end();
               setSocketOtaStateFailure("ota_stream_failed");
               emitSocketOtaTerminalAck(commandId, "failed", "ota_stream_failed");
               return false;
          }

          uint8_t buffer[1024];
          uint32_t bytesWritten = 0;
          int remaining = totalBytes;
          while (http.connected() && (remaining > 0 || remaining == -1)) {
               const size_t available = stream->available();
               if (available == 0) {
                    cooperativeDelayMs(1);
                    continue;
               }

               const size_t chunkSize = min(available, sizeof(buffer));
               const int readLen = stream->readBytes(buffer, chunkSize);
               if (readLen <= 0) {
                    cooperativeDelayMs(1);
                    continue;
               }

               const size_t written = Update.write(buffer, static_cast<size_t>(readLen));
               if (written != static_cast<size_t>(readLen)) {
                    Update.end(false);
                    http.end();
                    setSocketOtaStateFailure("update_write_failed");
                    emitSocketOtaTerminalAck(commandId, "failed", "update_write_failed");
                    return false;
               }

               bytesWritten += static_cast<uint32_t>(written);
               {
                    StateLock lock;
                    otaBytesReceived = bytesWritten;
               }
               if (remaining > 0) {
                    remaining -= readLen;
               }
               cooperativeYield();
          }

          const bool updateOk = Update.end(true);
          http.end();
          if (!updateOk) {
               setSocketOtaStateFailure("update_finalize_failed");
               emitSocketOtaTerminalAck(commandId, "failed", "update_finalize_failed");
               return false;
          }

          {
               StateLock lock;
               otaInProgress = false;
               otaHasResult = true;
               otaLastSuccess = true;
               otaEndMs = millis();
               otaBytesReceived = bytesWritten;
               otaTotalBytes = (totalBytes > 0) ? static_cast<uint32_t>(totalBytes) : bytesWritten;
               otaRebootPending = true;
               otaRebootAtMs = otaEndMs + kOtaRebootDelayMs;
               otaLastError[0] = '\0';
          }

          emitSocketOtaTerminalAck(commandId, "success", "reboot_pending");
          return true;
     }

     void processPendingSocketOtaCommand() {
          if (!kEnableSocketIo) {
               return;
          }
          String commandId;
          String otaUrl;
          String targetVersion;
          if (!popSocketOtaCommand(commandId, otaUrl, targetVersion)) {
               return;
          }
          logPrintf("[SIO] OTA command received. URL=%s\n", otaUrl.c_str());
          runSocketOtaUpdate(commandId, otaUrl, targetVersion);
     }

     String buildFrameJson();
     String buildSocketTelemetryJson(const DataPackagesConfig& config,
                                     const String& deviceId,
                                     const String& telemetryUuid);

     bool emitSocketTelemetry(uint32_t* emittedFrameSeq = nullptr, String* emittedTelemetryUuid = nullptr) {
          if (!kEnableSocketIo || !socketConnected) {
               return false;
          }

          DataPackagesConfig config;
          const String deviceIdSnapshot = socketDeviceId;
          String telemetryUuidSnapshot;
          uint32_t frameSeqSnapshot = 0;
          const bool spectrumPrepared = prepareSocketSpectrumTransfer(
              deviceIdSnapshot, &telemetryUuidSnapshot, &frameSeqSnapshot);
          {
               StateLock lock;
               config = dataPackagesConfig;
          }
          if (frameSeqSnapshot == 0) {
               StateLock lock;
               if (latestFrameAvailable) {
                    frameSeqSnapshot = latestFrameSeq;
               }
          }
          if (telemetryUuidSnapshot.isEmpty() && frameSeqSnapshot != 0) {
               char telemetryUuidText[37] = {0};
               buildTelemetryUuid(frameSeqSnapshot, telemetryUuidText, sizeof(telemetryUuidText));
               telemetryUuidSnapshot = String(telemetryUuidText);
               if (telemetryUuidSnapshot.isEmpty()) {
                    // Allocation pressure: drop this frame to avoid retry storms.
                    lastSocketTelemetryFrameSeqSent = frameSeqSnapshot;
                    if (spectrumPrepared) {
                         lastSpectrumFrameSeqSent = frameSeqSnapshot;
                         resetSocketSpectrumTransfer();
                    }
                    return false;
               }
          }

          if (!canSendSocketPayload(0, "Telemetry")) {
               if (frameSeqSnapshot != 0) {
                    lastSocketTelemetryFrameSeqSent = frameSeqSnapshot;
               }
               if (spectrumPrepared) {
                    if (frameSeqSnapshot != 0) {
                         lastSpectrumFrameSeqSent = frameSeqSnapshot;
                    }
                    resetSocketSpectrumTransfer();
               }
               return false;
          }

          String payload = buildSocketTelemetryJson(config, deviceIdSnapshot, telemetryUuidSnapshot);
          if (payload == "{\"available\":false}") {
               if (spectrumPrepared) {
                    resetSocketSpectrumTransfer();
               }
               return false;
          }

          const size_t payloadBytes = payload.length();
          if (!canSendSocketPayload(payloadBytes, "Telemetry")) {
               if (frameSeqSnapshot != 0) {
                    lastSocketTelemetryFrameSeqSent = frameSeqSnapshot;
               }
               if (spectrumPrepared) {
                    if (frameSeqSnapshot != 0) {
                         lastSpectrumFrameSeqSent = frameSeqSnapshot;
                    }
                    resetSocketSpectrumTransfer();
               }
               return false;
          }

          if (!socketEmitEvent("device:telemetry", payload)) {
               if (frameSeqSnapshot != 0) {
                    lastSocketTelemetryFrameSeqSent = frameSeqSnapshot;
               }
               if (spectrumPrepared) {
                    if (frameSeqSnapshot != 0) {
                         lastSpectrumFrameSeqSent = frameSeqSnapshot;
                    }
                    resetSocketSpectrumTransfer();
               }
               return false;
          }
          logPrintf("[SIO] Telemetry sent (%u bytes).\n", static_cast<unsigned>(payloadBytes));
          lastSocketTelemetryFrameSeqSent = frameSeqSnapshot;
          if (emittedFrameSeq != nullptr) {
               *emittedFrameSeq = frameSeqSnapshot;
          }
          if (emittedTelemetryUuid != nullptr) {
               *emittedTelemetryUuid = telemetryUuidSnapshot;
          }
          return true;
     }

     void emitSocketMetadataPackage() {
          if (!kEnableSocketIo) {
               return;
          }
          DataPackagesConfig config;
          String deviceId;
          String metadataFirmwareVersionSnapshot;
          String metadataSensorSnapshot;
          String metadataSiteSnapshot;
          String metadataZoneSnapshot;
          String metadataIpSnapshot;
          {
               StateLock lock;
               config = dataPackagesConfig;
               deviceId = socketDeviceId;
               metadataFirmwareVersionSnapshot = metadataFirmwareVersion;
               metadataSensorSnapshot = metadataSensorVersion;
               metadataSiteSnapshot = metadataSite;
               metadataZoneSnapshot = metadataZone;
          }
          if (WiFi.status() == WL_CONNECTED) {
               metadataIpSnapshot = WiFi.localIP().toString();
          } else {
               metadataIpSnapshot = WiFi.softAPIP().toString();
          }
          if (metadataIpSnapshot.isEmpty()) {
               metadataIpSnapshot = "0.0.0.0";
          }
          if (!hasAnyMetadataField(config)) {
               return;
          }

          String payload = "{";
          bool first = true;
          auto appendString = [&](const char* name, const String& value) {
               if (!first) {
                    payload += ',';
               }
               payload += '"';
               payload += name;
               payload += "\":\"";
               payload += jsonEscape(value);
               payload += "\"";
               first = false;
          };

          if (config.includeMetaFirmware) {
               appendString("version_firmware", metadataFirmwareVersionSnapshot);
          }
          if (config.includeMetaSensor) {
               appendString("sensorVersion", metadataSensorSnapshot);
          }
          if (config.includeMetaSite) {
               appendString("site", metadataSiteSnapshot);
          }
          if (config.includeMetaZone) {
               appendString("zone", metadataZoneSnapshot);
          }
          if (config.includeMetaUuid) {
               appendString("uuid", String(deviceUuidText));
          }
          if (config.includeMetaDeviceId) {
               appendString("deviceId", deviceId);
          }
          appendString("ip", metadataIpSnapshot);
          payload += "}";
          const bool sent = socketEmitEvent("device:metadata", payload);
          if (sent) {
               logPrintf("[SIO] Metadata sent (%u bytes).\n", static_cast<unsigned>(payload.length()));
          }
     }

     void applySocketConfig(bool forceReconnect = false) {
          if (!kEnableSocketIo) {
               socketConfigured = false;
               socketConnected = false;
               socketServerUrl = "";
               socketToken = "";
               socketHost = "";
               socketPath = "";
               socketPort = 0;
               socketSecure = false;
               return;
          }
          String url;
          {
               StateLock lock;
               url = socketServerUrl;
          }
          url.trim();

          if (url.isEmpty()) {
               socketConfigured = false;
               socketHost = "";
               socketPath = "";
               socketPort = 0;
               socketSecure = false;
               if (forceReconnect || socketConnected) {
                    socketIO.disconnect();
                    socketConnected = false;
               }
               return;
          }

          SocketEndpoint endpoint;
          if (!parseSocketServerUrl(url, endpoint)) {
               socketConfigured = false;
               return;
          }

          socketConfigured = endpoint.valid;
          socketSecure = endpoint.secure;
          socketHost = endpoint.host;
          socketPort = endpoint.port;
          socketPath = endpoint.path;

          if (forceReconnect) {
               socketConnected = false;
               socketIO.disconnect();
               lastSocketConnectAttemptMs = 0;
               lastSocketHeartbeatMs = 0;
               lastSocketTelemetryMs = 0;
               lastSocketMetadataMs = 0;
               lastSpectrumFrameSeqSent = 0;
               resetSocketSpectrumTransfer();
          }
     }

     void ensureSocketConnection() {
          if (!kEnableSocketIo) {
               return;
          }
          if (!socketConfigured || socketConnected) {
               return;
          }
          if (WiFi.status() != WL_CONNECTED) {
               return;
          }
          const uint32_t now = millis();
          if (now - lastSocketConnectAttemptMs < kSocketReconnectIntervalMs) {
               return;
          }
          lastSocketConnectAttemptMs = now;

          String token;
          {
               StateLock lock;
               token = socketToken;
          }

          String path = socketPath;
          path += (path.indexOf('?') >= 0) ? "&" : "?";
          path += "EIO=4&transport=websocket&clientType=device";
          path += "&deviceId=" + urlEncode(socketDeviceId);
          path += "&token=" + urlEncode(token);

          logPrintf("[SIO] Connecting to %s://%s:%u%s\n", socketSecure ? "wss" : "ws", socketHost.c_str(), socketPort, path.c_str());
          if (socketSecure) {
               socketIO.beginSSL(socketHost.c_str(), socketPort, path.c_str());
          } else {
               socketIO.begin(socketHost.c_str(), socketPort, path.c_str());
          }
     }

     void socketIoEvent(socketIOmessageType_t type, uint8_t* payload, size_t length) {
          if (!kEnableSocketIo) {
               return;
          }
          switch (type) {
               case sIOtype_DISCONNECT:
                    socketConnected = false;
                    resetSocketSpectrumTransfer();
                    {
                         const uint32_t now = millis();
                         const bool canLogNow = (now - lastSocketDisconnectLogMs) >= kSocketDisconnectLogMinIntervalMs;
                         if (!canLogNow) {
                              ++socketDisconnectSuppressedCount;
                              break;
                         }

                         if (socketDisconnectSuppressedCount > 0) {
                              logPrintf(
                                  "[SIO] Suppressed %lu repeated disconnect logs.\n",
                                  static_cast<unsigned long>(socketDisconnectSuppressedCount));
                              socketDisconnectSuppressedCount = 0;
                         }

                         if (payload != nullptr && length > 0) {
                              logPrintf(
                                  "[SIO] Disconnected (%.*s)\n",
                                  static_cast<int>(length),
                                  reinterpret_cast<const char*>(payload));
                         } else {
                              logPrintln("[SIO] Disconnected");
                         }
                         lastSocketDisconnectLogMs = now;
                    }
                    break;
               case sIOtype_CONNECT:
                    socketConnected = true;
                    socketIO.send(sIOtype_CONNECT, "/");
                    lastSocketHeartbeatMs = 0;
                    lastSocketTelemetryMs = 0;
                    lastSocketMetadataMs = 0;
                    lastSpectrumFrameSeqSent = 0;
                    resetSocketSpectrumTransfer();
                    if (socketDisconnectSuppressedCount > 0) {
                         logPrintf(
                             "[SIO] Suppressed %lu repeated disconnect logs.\n",
                             static_cast<unsigned long>(socketDisconnectSuppressedCount));
                         socketDisconnectSuppressedCount = 0;
                    }
                    logPrintln("[SIO] Connected");
                    break;
               case sIOtype_EVENT: {
                    if (payload == nullptr || length == 0 || length > kSocketCommandPayloadMaxBytes) {
                         break;
                    }

                    if (!containsBytePattern(payload, length, "\"device:command\"")) {
                         break;
                    }

                    char commandIdBuf[sizeof(socketPendingCommandId)] = {0};
                    char commandTypeBuf[24] = {0};
                    char otaUrlBuf[sizeof(socketPendingOtaUrl)] = {0};
                    char targetVersionBuf[sizeof(socketPendingOtaTargetVersion)] = {0};
                    char targetDeviceIdBuf[96] = {0};
                    char targetUuidBuf[48] = {0};

                    const String commandId = extractJsonStringFieldFromSocketPayload(
                                                 payload, length, "commandId", commandIdBuf, sizeof(commandIdBuf))
                                                 ? String(commandIdBuf)
                                                 : String();
                    String commandType = extractJsonStringFieldFromSocketPayload(
                                             payload, length, "command", commandTypeBuf, sizeof(commandTypeBuf))
                                             ? String(commandTypeBuf)
                                             : String();
                    if (commandType.isEmpty()) {
                         if (extractJsonStringFieldFromSocketPayload(
                                 payload, length, "type", commandTypeBuf, sizeof(commandTypeBuf))) {
                              commandType = String(commandTypeBuf);
                         }
                    }
                    String otaUrl = extractJsonStringFieldFromSocketPayload(
                                        payload, length, "otaUrl", otaUrlBuf, sizeof(otaUrlBuf))
                                        ? String(otaUrlBuf)
                                        : String();
                    if (otaUrl.isEmpty()) {
                         if (extractJsonStringFieldFromSocketPayload(
                                 payload, length, "url", otaUrlBuf, sizeof(otaUrlBuf))) {
                              otaUrl = String(otaUrlBuf);
                         }
                    }
                    const String targetVersion = extractJsonStringFieldFromSocketPayload(
                                                     payload,
                                                     length,
                                                     "targetVersion",
                                                     targetVersionBuf,
                                                     sizeof(targetVersionBuf))
                                                     ? String(targetVersionBuf)
                                                     : String();
                    const String targetDeviceId = extractJsonStringFieldFromSocketPayload(
                                                      payload,
                                                      length,
                                                      "deviceId",
                                                      targetDeviceIdBuf,
                                                      sizeof(targetDeviceIdBuf))
                                                      ? String(targetDeviceIdBuf)
                                                      : String();
                    const String targetUuid = extractJsonStringFieldFromSocketPayload(
                                                  payload,
                                                  length,
                                                  "uuid",
                                                  targetUuidBuf,
                                                  sizeof(targetUuidBuf))
                                                  ? String(targetUuidBuf)
                                                  : String();

                    if (isSocketOtaCommandType(commandType) && !otaUrl.isEmpty()) {
                         if (!matchesSocketCommandTarget(targetDeviceId, targetUuid)) {
                              logPrintln("[SIO] OTA command ignored: target mismatch.");
                              break;
                         }
                         if (!queueSocketOtaCommand(commandId, otaUrl, targetVersion)) {
                              emitSocketOtaTerminalAck(commandId, "busy", "ota_busy");
                         }
                         break;
                    }

                    if (!commandId.isEmpty()) {
                         StateLock lock;
                         strncpy(socketPendingCommandId, commandId.c_str(), sizeof(socketPendingCommandId) - 1);
                         socketPendingCommandId[sizeof(socketPendingCommandId) - 1] = '\0';
                         socketCommandAckPending = true;
                         logPrintf("[SIO] Command ack queued: %s\n", socketPendingCommandId);
                    }
                    break;
               }
               default:
                    break;
          }
     }
