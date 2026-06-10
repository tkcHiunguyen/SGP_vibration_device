     void printConfigSummary() {
          if (!kEnableAdxlConfigLogs) {
               return;
          }
          uint8_t bw = 0, df = 0, pw = 0, fc = 0;
          adxlReadReg(REG_BW_RATE, bw);
          adxlReadReg(REG_DATA_FORMAT, df);
          adxlReadReg(REG_POWER_CTL, pw);
          adxlReadReg(REG_FIFO_CTL, fc);

          logPrintf("BW_RATE=0x%02X (ODR code=0x%X LOW_POWER=%u)\n", bw, bw & 0x0F, (bw >> 4) & 0x01);
          logPrintf("DATA_FORMAT=0x%02X (FULL_RES=%u RANGE=%u)\n", df, (df >> 3) & 0x01, df & 0x03);
          logPrintf("POWER_CTL=0x%02X (MEASURE=%u)\n", pw, (pw >> 3) & 0x01);
          logPrintf("FIFO_CTL=0x%02X (MODE=%u WM=%u)\n", fc, (fc >> 6) & 0x03, fc & 0x1F);
     }

     void maybeSendUartFrame(const float meanX, const float meanY, const float meanZ, const float vib, const float fs) {
          if (!ENABLE_UART_FRAME) {
               return;
          }

          const uint32_t magic = FRAME_MAGIC;
          const uint32_t seq = frameSeq++;
          const uint16_t n = static_cast<uint16_t>(FFT_SIZE);
          const uint16_t fsHz = static_cast<uint16_t>(fs + 0.5f);
          const uint32_t timestampMs = millis();
          const uint8_t axes = 3u;
          const uint8_t rangeG = (RANGE_BITS == 0x03) ? 16u : 8u;
          const uint16_t flags = 0x0001u;
          uint32_t crc = 0xFFFFFFFFu;

          serialWriteWithCrc(&magic, sizeof(magic), crc);
          serialWriteWithCrc(&FRAME_VERSION, sizeof(FRAME_VERSION), crc);
          serialWriteWithCrc(&seq, sizeof(seq), crc);
          serialWriteWithCrc(&n, sizeof(n), crc);
          serialWriteWithCrc(&fsHz, sizeof(fsHz), crc);
          serialWriteWithCrc(&timestampMs, sizeof(timestampMs), crc);
          serialWriteWithCrc(&axes, sizeof(axes), crc);
          serialWriteWithCrc(&rangeG, sizeof(rangeG), crc);
          serialWriteWithCrc(&flags, sizeof(flags), crc);
          serialWriteWithCrc(deviceUuid, sizeof(deviceUuid), crc);
          serialWriteWithCrc(&meanX, sizeof(meanX), crc);
          serialWriteWithCrc(&meanY, sizeof(meanY), crc);
          serialWriteWithCrc(&meanZ, sizeof(meanZ), crc);
          serialWriteWithCrc(&vib, sizeof(vib), crc);

          for (size_t i = 0; i < FFT_SIZE; ++i) {
               serialWriteWithCrc(&frameXBuf[i], sizeof(int16_t), crc);
               serialWriteWithCrc(&frameYBuf[i], sizeof(int16_t), crc);
               serialWriteWithCrc(&frameZBuf[i], sizeof(int16_t), crc);
          }

          crc ^= 0xFFFFFFFFu;
          Serial.write(reinterpret_cast<const uint8_t*>(&crc), sizeof(crc));
     }

     bool captureFrame1024() {
          size_t idx = 0;
          const uint32_t t0 = micros();
          const uint32_t captureStartMs = millis();
          uint32_t lastProgressMs = captureStartMs;
          uint32_t zeroEntryCycles = 0;
          uint8_t lastEntries = 0;

          while (idx < FFT_SIZE) {
               const uint32_t nowMs = millis();
               const bool hardTimeout = (nowMs - captureStartMs) >= kCaptureHardTimeoutMs;
               const bool progressTimeout = (nowMs - lastProgressMs) >= kCaptureProgressTimeoutMs;
               if (hardTimeout || progressTimeout) {
                    logPrintf(
                        "[ADXL345] Capture timeout: idx=%u/%u, elapsed=%lums, no_progress=%lums, fifo_last=%u, zero_cycles=%lu, freeHeap=%lu\n",
                        static_cast<unsigned>(idx),
                        static_cast<unsigned>(FFT_SIZE),
                        static_cast<unsigned long>(nowMs - captureStartMs),
                        static_cast<unsigned long>(nowMs - lastProgressMs),
                        static_cast<unsigned>(lastEntries),
                        static_cast<unsigned long>(zeroEntryCycles),
                        static_cast<unsigned long>(ESP.getFreeHeap()));
                    ++captureTimeoutCount;
                    return false;
               }

               uint8_t entries = adxlFifoEntries();
               lastEntries = entries;
               if (entries == 0) {
                    ++zeroEntryCycles;
                    cooperativeDelayMs(1);
                    continue;
               }
               zeroEntryCycles = 0;

               while (entries > 0 && idx < FFT_SIZE) {
                    int16_t x = 0, y = 0, z = 0;
                    if (!adxlReadXYZRaw(x, y, z)) {
                         ++i2cReadErrorCount;
                         return false;
                    }
                    frameXBuf[idx] = x;
                    frameYBuf[idx] = y;
                    frameZBuf[idx] = z;
                    --entries;
                    ++idx;
                    lastProgressMs = millis();
                    if ((idx & 0x3Fu) == 0) {
                         cooperativeYield();
                    }
               }
          }

          const uint32_t dtUs = micros() - t0;
          const uint32_t captureElapsedMs = millis() - captureStartMs;
          if (captureElapsedMs > kCaptureProgressTimeoutMs) {
               logPrintf(
                   "[ADXL345] Capture slow: %lums for %u samples (freeHeap=%lu)\n",
                   static_cast<unsigned long>(captureElapsedMs),
                   static_cast<unsigned>(FFT_SIZE),
                   static_cast<unsigned long>(ESP.getFreeHeap()));
          }
          const float fs = (dtUs > 0) ? (1000000.0f * static_cast<float>(FFT_SIZE) / static_cast<float>(dtUs)) : 0.0f;

          float sumX = 0.0f;
          float sumY = 0.0f;
          float sumZ = 0.0f;
          int16_t rawMinX = frameXBuf[0], rawMaxX = frameXBuf[0];
          int16_t rawMinY = frameYBuf[0], rawMaxY = frameYBuf[0];
          int16_t rawMinZ = frameZBuf[0], rawMaxZ = frameZBuf[0];
          for (size_t i = 0; i < FFT_SIZE; ++i) {
               const int16_t rx = frameXBuf[i];
               const int16_t ry = frameYBuf[i];
               const int16_t rz = frameZBuf[i];
               rawMinX = rx < rawMinX ? rx : rawMinX;
               rawMaxX = rx > rawMaxX ? rx : rawMaxX;
               rawMinY = ry < rawMinY ? ry : rawMinY;
               rawMaxY = ry > rawMaxY ? ry : rawMaxY;
               rawMinZ = rz < rawMinZ ? rz : rawMinZ;
               rawMaxZ = rz > rawMaxZ ? rz : rawMaxZ;
               sumX += static_cast<float>(rx);
               sumY += static_cast<float>(ry);
               sumZ += static_cast<float>(rz);
               if ((i & 0x7Fu) == 0x7Fu) {
                    cooperativeYield();
               }
          }

          const float meanX = sumX / static_cast<float>(FFT_SIZE) / 256.0f;
          const float meanY = sumY / static_cast<float>(FFT_SIZE) / 256.0f;
          const float meanZ = sumZ / static_cast<float>(FFT_SIZE) / 256.0f;
          const float rawMeanX = sumX / static_cast<float>(FFT_SIZE);
          const float rawMeanY = sumY / static_cast<float>(FFT_SIZE);
          const float rawMeanZ = sumZ / static_cast<float>(FFT_SIZE);

          float vib = 0.0f;
          if (ENABLE_UART_FRAME) {
               for (size_t i = 0; i < FFT_SIZE; ++i) {
                    const float gx = static_cast<float>(frameXBuf[i]) / 256.0f - meanX;
                    const float gy = static_cast<float>(frameYBuf[i]) / 256.0f - meanY;
                    const float gz = static_cast<float>(frameZBuf[i]) / 256.0f - meanZ;
                    vib += gx * gx + gy * gy + gz * gz;
               }
               vib = sqrtf(vib / static_cast<float>(FFT_SIZE));
          }

          float offsetXSnapshot = 0.0f;
          float offsetYSnapshot = 0.0f;
          float offsetZSnapshot = 0.0f;
          bool calibrationThisFrame = false;
          bool calibrationWasAuto = false;
          bool calibrationApplied = false;
          bool calibrationFrameStable = true;
          float calibrationStdX = 0.0f;
          float calibrationStdY = 0.0f;
          float calibrationStdZ = 0.0f;
          float calibrationPeakLsb = 0.0f;
          {
               StateLock lock;
               calibrationThisFrame = calibrationInProgress;
               calibrationWasAuto = calibrationRequestedByAuto;
          }

          if (calibrationThisFrame) {
               float varX = 0.0f;
               float varY = 0.0f;
               float varZ = 0.0f;
               for (size_t i = 0; i < FFT_SIZE; ++i) {
                    const float dx = static_cast<float>(frameXBuf[i]) - rawMeanX;
                    const float dy = static_cast<float>(frameYBuf[i]) - rawMeanY;
                    const float dz = static_cast<float>(frameZBuf[i]) - rawMeanZ;
                    varX += dx * dx;
                    varY += dy * dy;
                    varZ += dz * dz;
                    const float absDx = fabsf(dx);
                    const float absDy = fabsf(dy);
                    const float absDz = fabsf(dz);
                    calibrationPeakLsb = absDx > calibrationPeakLsb ? absDx : calibrationPeakLsb;
                    calibrationPeakLsb = absDy > calibrationPeakLsb ? absDy : calibrationPeakLsb;
                    calibrationPeakLsb = absDz > calibrationPeakLsb ? absDz : calibrationPeakLsb;
                    if ((i & 0x7Fu) == 0x7Fu) {
                         cooperativeYield();
                    }
               }
               const float invSamples = 1.0f / static_cast<float>(FFT_SIZE);
               calibrationStdX = sqrtf(varX * invSamples);
               calibrationStdY = sqrtf(varY * invSamples);
               calibrationStdZ = sqrtf(varZ * invSamples);
               float worstStdLsb = calibrationStdX;
               worstStdLsb = calibrationStdY > worstStdLsb ? calibrationStdY : worstStdLsb;
               worstStdLsb = calibrationStdZ > worstStdLsb ? calibrationStdZ : worstStdLsb;
               calibrationFrameStable = worstStdLsb <= kCalibrationStillStdThresholdLsb &&
                                        calibrationPeakLsb <= kCalibrationPeakThresholdLsb;
          }

          {
               StateLock lock;
               if (calibrationThisFrame) {
                    calibrationInProgress = false;
                    calibrationRequestedByAuto = false;
                    lastCalibrationAttemptMs = millis();
                    autoCalibHasReferenceMean = false;
                    autoCalibReferenceFrameSeq = 0;
                    if (calibrationFrameStable) {
                         offsetXRaw = rawMeanX;
                         offsetYRaw = rawMeanY;
                         offsetZRaw = rawMeanZ;
                         calibrationDone = true;
                         lastCalibrationAppliedMs = lastCalibrationAttemptMs;
                         calibrationApplied = true;
                    }
               }
               offsetXSnapshot = offsetXRaw;
               offsetYSnapshot = offsetYRaw;
               offsetZSnapshot = offsetZRaw;
          }

          {
               StateLock lock;
               if (!socketSpectrumTransferActive) {
                    float sumX = 0.0f;
                    float sumY = 0.0f;
                    float sumZ = 0.0f;
                    for (size_t i = 0; i < FFT_SIZE; ++i) {
                         frameXBuf[i] = static_cast<int16_t>(lroundf(static_cast<float>(frameXBuf[i]) - offsetXSnapshot));
                         frameYBuf[i] = static_cast<int16_t>(lroundf(static_cast<float>(frameYBuf[i]) - offsetYSnapshot));
                         frameZBuf[i] = static_cast<int16_t>(lroundf(static_cast<float>(frameZBuf[i]) - offsetZSnapshot));
                         sumX += static_cast<float>(frameXBuf[i]);
                         sumY += static_cast<float>(frameYBuf[i]);
                         sumZ += static_cast<float>(frameZBuf[i]);
                    }
                    const float correctedMeanX = sumX / static_cast<float>(FFT_SIZE);
                    const float correctedMeanY = sumY / static_cast<float>(FFT_SIZE);
                    const float correctedMeanZ = sumZ / static_cast<float>(FFT_SIZE);

                    // DigiDucer-calibrated acceleration: remove DC/gravity over the frame, then RMS.
                    // m/s^2 = raw * (9.80665 / 256) * axis_gain; accel*G vars store calibrated g-equivalent.
                    float sumX2 = 0.0f;
                    float sumY2 = 0.0f;
                    float sumZ2 = 0.0f;
                    for (size_t i = 0; i < FFT_SIZE; ++i) {
                         const float x = static_cast<float>(frameXBuf[i]) - correctedMeanX;
                         const float y = static_cast<float>(frameYBuf[i]) - correctedMeanY;
                         const float z = static_cast<float>(frameZBuf[i]) - correctedMeanZ;
                         sumX2 += x * x;
                         sumY2 += y * y;
                         sumZ2 += z * z;
                    }
                    accelXG = (sqrtf(sumX2 / static_cast<float>(FFT_SIZE)) / kLsbPerG) * kAdxlGainX;
                    accelYG = (sqrtf(sumY2 / static_cast<float>(FFT_SIZE)) / kLsbPerG) * kAdxlGainY;
                    accelZG = (sqrtf(sumZ2 / static_cast<float>(FFT_SIZE)) / kLsbPerG) * kAdxlGainZ;
                    const float vxMms = computeVelocityRmsMmsFromSamples(frameXBuf, FFT_SIZE, correctedMeanX, kAdxlGainX, fs);
                    const float vyMms = computeVelocityRmsMmsFromSamples(frameYBuf, FFT_SIZE, correctedMeanY, kAdxlGainY, fs);
                    const float vzMms = computeVelocityRmsMmsFromSamples(frameZBuf, FFT_SIZE, correctedMeanZ, kAdxlGainZ, fs);
                    velocityXRmsMms = vxMms;
                    velocityYRmsMms = vyMms;
                    velocityZRmsMms = vzMms;
                    velocityRmsMms = max(vxMms, max(vyMms, vzMms));
                    velocityRmsEffectiveBandMaxHz = min(kVelocityRmsBandMaxHz, 0.45f * fs);
                    velocityRmsBandLimited = velocityRmsEffectiveBandMaxHz < kVelocityRmsBandMaxHz;
                    frameFsHz = fs;
                    latestFrameEndMs = millis();
                    latestFrameAvailable = true;
                    ++latestFrameSeq;
                    latestRawFrameSeq = latestFrameSeq;
                    latestRawMeanX = rawMeanX;
                    latestRawMeanY = rawMeanY;
                    latestRawMeanZ = rawMeanZ;
               }
          }

          if (calibrationThisFrame) {
               if (calibrationApplied) {
                    logPrintf(
                        "[CAL] %s zero-offset calibration updated (std_lsb: x=%.2f y=%.2f z=%.2f, peak=%.1f).\n",
                        calibrationWasAuto ? "Auto" : "Manual",
                        calibrationStdX,
                        calibrationStdY,
                        calibrationStdZ,
                        calibrationPeakLsb);
               } else {
                    logPrintf(
                        "[CAL] %s calibration skipped (motion too high, std_lsb: x=%.2f y=%.2f z=%.2f, peak=%.1f).\n",
                        calibrationWasAuto ? "Auto" : "Manual",
                        calibrationStdX,
                        calibrationStdY,
                        calibrationStdZ,
                        calibrationPeakLsb);
               }
          }
          {
               StateLock lock;
               if (kEnableCaptureLogs) {
                    const float accelRmsMps2 = sqrtf((accelXG * kGravityMps2) * (accelXG * kGravityMps2) +
                                                     (accelYG * kGravityMps2) * (accelYG * kGravityMps2) +
                                                     (accelZG * kGravityMps2) * (accelZG * kGravityMps2));
                    logPrintf("[CAP] seq=%lu samples=%u fs=%.2fHz duration=%.1fms dropped=%lu fifo_overrun=%lu\n",
                              static_cast<unsigned long>(latestFrameSeq),
                              static_cast<unsigned>(FFT_SIZE),
                              frameFsHz,
                              static_cast<double>(dtUs) / 1000.0,
                              static_cast<unsigned long>(droppedSamples),
                              static_cast<unsigned long>(fifoOverrunCount));
                    logPrintf("[CAP] raw_minmax x=%d..%d y=%d..%d z=%d..%d mean_lsb x=%.2f y=%.2f z=%.2f\n",
                              static_cast<int>(rawMinX),
                              static_cast<int>(rawMaxX),
                              static_cast<int>(rawMinY),
                              static_cast<int>(rawMaxY),
                              static_cast<int>(rawMinZ),
                              static_cast<int>(rawMaxZ),
                              rawMeanX,
                              rawMeanY,
                              rawMeanZ);
                    logPrintf("[CAP] rms_mps2 ax=%.3f ay=%.3f az=%.3f accel=%.3f velocity_mms=%.3f\n",
                              accelXG * kGravityMps2,
                              accelYG * kGravityMps2,
                              accelZG * kGravityMps2,
                              accelRmsMps2,
                              velocityRmsMms);
               }
          }
          maybeSendUartFrame(meanX, meanY, meanZ, vib, fs);
          return true;
     }

     void setupAdxl345() {
          pinMode(ADXL_CS_LEVEL_PIN, OUTPUT);
          pinMode(ADXL_SDO_LEVEL_PIN, OUTPUT);
          digitalWrite(ADXL_CS_LEVEL_PIN, HIGH);  // CS high -> I2C mode
          digitalWrite(ADXL_SDO_LEVEL_PIN, LOW);  // SDO low -> address 0x53
          delay(10);

          Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
          Wire.setClock(kI2cClockHz);
          if (kEnableAdxlConfigLogs) {
               logPrintf(
                   "[I2C] Clock=%lu Hz | capture_guard progress=%lums hard=%lums\n",
                   static_cast<unsigned long>(kI2cClockHz),
                   static_cast<unsigned long>(kCaptureProgressTimeoutMs),
                   static_cast<unsigned long>(kCaptureHardTimeoutMs));
          }

          uint8_t devid = 0;
          if (!adxlReadReg(REG_DEVID, devid)) {
               logPrintln("ERROR: cannot read DEVID. Check wiring/power.");
               StateLock lock;
               sensorOnline = false;
               adxlFaultLatched = true;
               return;
          }

          if (devid != 0xE5) {
               logPrintf("ERROR: ADXL345 not detected correctly. DEVID=0x%02X\n", devid);
               StateLock lock;
               sensorOnline = false;
               adxlFaultLatched = true;
               return;
          }

          adxlWriteReg(REG_POWER_CTL, 0x00);
          adxlWriteReg(REG_BW_RATE, 0x0F);                                         // 3200S/s, low-power off
          adxlWriteReg(REG_DATA_FORMAT, static_cast<uint8_t>(0x08 | RANGE_BITS));  // FULL_RES + range
          adxlWriteReg(REG_FIFO_CTL, 0x00);
          adxlWriteReg(REG_FIFO_CTL, 0x90);   // stream mode, watermark 16
          adxlWriteReg(REG_POWER_CTL, 0x08);  // measure mode

          {
               StateLock lock;
               sensorOnline = true;
               adxlFaultLatched = false;
          }
     }

     bool isSensorOnline() {
          StateLock lock;
          return sensorOnline;
     }

     void setSensorState(bool online, bool started, uint32_t stableSinceMs, bool faultLatched = false) {
          StateLock lock;
          sensorOnline = online;
          adxlFaultLatched = faultLatched;
          samplingStarted = started;
          transportStableSinceMs = stableSinceMs;
          captureRequested = false;
          captureInProgress = false;
          calibrationRequested = false;
          calibrationInProgress = false;
          calibrationRequestedByAuto = false;
          calibrationDone = false;
          lastCalibrationAppliedMs = 0;
          lastCalibrationAttemptMs = 0;
          latestRawFrameSeq = 0;
          latestRawMeanX = 0.0f;
          latestRawMeanY = 0.0f;
          latestRawMeanZ = 0.0f;
          autoCalibHasReferenceMean = false;
          autoCalibReferenceFrameSeq = 0;
          autoCalibReferenceMeanX = 0.0f;
          autoCalibReferenceMeanY = 0.0f;
          autoCalibReferenceMeanZ = 0.0f;
     }

     void setTransportStableSince(uint32_t stableSinceMs) {
          StateLock lock;
          transportStableSinceMs = stableSinceMs;
     }

     void setSamplingStarted(bool started) {
          StateLock lock;
          samplingStarted = started;
     }

     void getSamplingState(bool& started, bool& online, uint32_t& stableSinceMs) {
          StateLock lock;
          started = samplingStarted;
          online = sensorOnline;
          stableSinceMs = transportStableSinceMs;
     }

     bool tryBeginPeriodicCapture(bool& online) {
          StateLock lock;
          online = sensorOnline;
          if (!samplingStarted || !sensorOnline || captureInProgress || calibrationRequested || calibrationInProgress) {
               return false;
          }
          if (latestFrameAvailable) {
               const uint32_t now = millis();
               if ((now - latestFrameEndMs) < kPeriodicCaptureIntervalMs) {
                    return false;
               }
          }
          captureInProgress = true;
          return true;
     }

     void finishPeriodicCapture() {
          StateLock lock;
          captureInProgress = false;
     }

     bool tryBeginCalibrationRequest(bool& online) {
          StateLock lock;
          online = sensorOnline;
          if (!samplingStarted || !sensorOnline || !calibrationRequested || calibrationInProgress) {
               return false;
          }
          calibrationRequested = false;
          calibrationInProgress = true;
          return true;
     }

     bool queueAutoCalibrationRequest() {
          if (!kEnableAutoAxisCalibration) {
               return false;
          }

          const uint32_t now = millis();
          StateLock lock;
          if (!samplingStarted || !sensorOnline || captureInProgress || calibrationRequested || calibrationInProgress) {
               return false;
          }

          const uint32_t sinceAttempt =
              (lastCalibrationAttemptMs == 0) ? 0xFFFFFFFFu : (now - lastCalibrationAttemptMs);
          if (sinceAttempt < kAutoAxisCalibrationRetryMs) {
               return false;
          }

          const bool neverCalibrated = (lastCalibrationAppliedMs == 0);
          const bool intervalElapsed =
              !neverCalibrated && ((now - lastCalibrationAppliedMs) >= kAutoAxisCalibrationIntervalMs);
          if (!neverCalibrated && !intervalElapsed) {
               return false;
          }

          if (!neverCalibrated) {
               if (latestRawFrameSeq == 0) {
                    return false;
               }

               if (!autoCalibHasReferenceMean) {
                    autoCalibHasReferenceMean = true;
                    autoCalibReferenceFrameSeq = latestRawFrameSeq;
                    autoCalibReferenceMeanX = latestRawMeanX;
                    autoCalibReferenceMeanY = latestRawMeanY;
                    autoCalibReferenceMeanZ = latestRawMeanZ;
                    return false;
               }

               if (autoCalibReferenceFrameSeq == latestRawFrameSeq) {
                    return false;
               }

               const float deltaX = fabsf(latestRawMeanX - autoCalibReferenceMeanX);
               const float deltaY = fabsf(latestRawMeanY - autoCalibReferenceMeanY);
               const float deltaZ = fabsf(latestRawMeanZ - autoCalibReferenceMeanZ);
               float maxDelta = deltaX;
               maxDelta = deltaY > maxDelta ? deltaY : maxDelta;
               maxDelta = deltaZ > maxDelta ? deltaZ : maxDelta;
               if (maxDelta > kAutoAxisCalibrationMeanDeltaThresholdLsb) {
                    autoCalibReferenceFrameSeq = latestRawFrameSeq;
                    autoCalibReferenceMeanX = latestRawMeanX;
                    autoCalibReferenceMeanY = latestRawMeanY;
                    autoCalibReferenceMeanZ = latestRawMeanZ;
                    return false;
               }
          }

          calibrationRequested = true;
          calibrationRequestedByAuto = true;
          calibrationDone = false;
          captureRequested = false;
          return true;
     }

     void networkLoopStep() {
          server.handleClient();
          bool shouldRestartForOta = false;
          bool otaBusySnapshot = false;
          const uint32_t nowMs = millis();
          {
               StateLock lock;
               if (otaRebootPending && static_cast<int32_t>(nowMs - otaRebootAtMs) >= 0) {
                    shouldRestartForOta = true;
               }
               otaBusySnapshot = otaInProgress || otaRebootPending;
          }
          if (shouldRestartForOta) {
               logPrintln("[OTA] Rebooting after successful update...");
               ESP.restart();
               return;
          }
          maintainWifi();
          if (!otaBusySnapshot) {
               updateTemperatureSensor();
          }
          if (kEnableSocketIo) {
               if (otaBusySnapshot) {
                    return;
               }
               const bool staConnectedNow = (WiFi.status() == WL_CONNECTED);
               if (!staConnectedNow) {
                    if (!socketServicePausedForWifi) {
                         socketServicePausedForWifi = true;
                         socketConnected = false;
                         resetSocketSpectrumTransfer();
                         socketIO.disconnect();
                         logPrintln("[SIO] Paused while STA disconnected.");
                    }
               } else {
                    if (socketServicePausedForWifi) {
                         socketServicePausedForWifi = false;
                         socketConnected = false;
                         lastSocketConnectAttemptMs = 0;
                         logPrintln("[SIO] Resuming after STA reconnected.");
                    }
                    const bool recentHttpActivity = (nowMs - lastHttpActivityMs) <= kSocketUiActivityWindowMs;
                    const uint32_t socketReconnectIntervalMs = recentHttpActivity
                                                                   ? kSocketReconnectIntervalDuringHttpMs
                                                                   : kSocketReconnectIntervalMs;
                    const uint32_t socketLoopIntervalMs = recentHttpActivity
                                                              ? kSocketLoopIntervalDuringHttpMs
                                                              : kSocketLoopIntervalMs;
                    const bool deferSocketReconnectForHttp = recentHttpActivity && !socketConnected;
                    if (!deferSocketReconnectForHttp &&
                        nowMs - lastSocketServiceMs >= socketLoopIntervalMs) {
                         lastSocketServiceMs = nowMs;
                         socketIO.setReconnectInterval(socketReconnectIntervalMs);
                         socketIO.loop();

                         const bool allowConnectAttempt = !recentHttpActivity ||
                                                          (nowMs - lastSocketConnectAttemptMs >=
                                                           kSocketReconnectIntervalDuringHttpMs);
                         if (allowConnectAttempt) {
                              ensureSocketConnection();
                         }

                         if (socketConnected) {
                              char pendingAckCommandId[sizeof(socketPendingCommandId)] = {0};
                              bool hasPendingAck = false;
                              {
                                   StateLock lock;
                                   if (socketCommandAckPending && socketPendingCommandId[0] != '\0') {
                                        strncpy(pendingAckCommandId, socketPendingCommandId, sizeof(pendingAckCommandId) - 1);
                                        pendingAckCommandId[sizeof(pendingAckCommandId) - 1] = '\0';
                                        socketPendingCommandId[0] = '\0';
                                        socketCommandAckPending = false;
                                        hasPendingAck = true;
                                   }
                              }
                              if (hasPendingAck) {
                                   emitSocketCommandAck(String(pendingAckCommandId));
                                   logPrintf("[SIO] Command ack sent: %s\n", pendingAckCommandId);
                              }
                         }

                         if (socketConnected) {
                              DataPackagesConfig config;
                              {
                                   StateLock lock;
                                   config = dataPackagesConfig;
                              }
                              const uint32_t connectionIntervalMs = sanitizeTelemetryIntervalMs(config.connectionIntervalMs);
                              if (config.connectionEnabled &&
                                  nowMs - lastSocketHeartbeatMs >= connectionIntervalMs) {
                                   emitSocketConnectionPackage();
                                   lastSocketHeartbeatMs = nowMs;
                              }
                              if (!kSocketHeartbeatOnly) {
                                   const uint32_t telemetryIntervalMs = sanitizeTelemetryIntervalMs(config.telemetryIntervalMs);
                                   const uint32_t metadataIntervalMs = sanitizeTelemetryIntervalMs(config.metadataIntervalMs);
                                   if (config.telemetryEnabled &&
                                       nowMs - lastSocketTelemetryMs >= telemetryIntervalMs) {
                                        uint32_t latestFrameSeqSnapshot = 0;
                                        bool latestFrameReadySnapshot = false;
                                        {
                                             StateLock lock;
                                             latestFrameSeqSnapshot = latestFrameSeq;
                                             latestFrameReadySnapshot = latestFrameAvailable;
                                        }

                                        if (latestFrameReadySnapshot && latestFrameSeqSnapshot != 0 &&
                                            latestFrameSeqSnapshot != lastSocketTelemetryFrameSeqSent &&
                                            emitSocketTelemetry()) {
                                             lastSocketTelemetryMs = nowMs;
                                        }
                                   }
                                   if (config.metadataEnabled && nowMs - lastSocketMetadataMs >= metadataIntervalMs) {
                                        emitSocketMetadataPackage();
                                        lastSocketMetadataMs = nowMs;
                                   }
                                   processSocketSpectrumTransfer();
                              }
                         }
                    }
               }
          }

          processPendingSocketOtaCommand();
          // Give HTTP one more chance per loop in case socket maintenance consumed time.
          server.handleClient();
     }

     void sensorLoopStep() {
          bool otaBusySnapshot = false;
          {
               StateLock lock;
               otaBusySnapshot = otaInProgress || otaRebootPending;
          }
          if (otaBusySnapshot) {
               return;
          }

          bool started = false;
          bool online = false;
          uint32_t stableSinceMs = 0;
          getSamplingState(started, online, stableSinceMs);

          if (!started) {
               const bool transportReady = isTransportReadyForSampling();
               if (!transportReady) {
                    setTransportStableSince(0);
                    return;
               }

               const uint32_t now = millis();
               if (stableSinceMs == 0) {
                    setTransportStableSince(now);
               } else if ((now - stableSinceMs) >= kLinkStableDurationMs) {
                    logPrintln("[SYS] Transport stable. Starting ADXL345...");
                    setupAdxl345();
                    if (isSensorOnline()) {
                         printConfigSummary();
                         if (kEnableAdxlConfigLogs) {
                              logPrintf("Range setting: %s\n", (RANGE_BITS == 0x03) ? "+/-16g" : "+/-8g");
                         }
                         logPrintf(
                             "[ADXL345] Ready. Interval capture enabled (%lums).\n",
                             static_cast<unsigned long>(kPeriodicCaptureIntervalMs));
                         {
                              StateLock lock;
                              calibrationRequested = true;
                              calibrationRequestedByAuto = true;
                              calibrationDone = false;
                         }
                         logPrintln("[CAL] Auto zero-offset calibration queued at startup.");
                         setSamplingStarted(true);
                    } else {
                         logPrintln("[ADXL345] Init failed. Retrying...");
                         setTransportStableSince(now);
                    }
               }
               return;
          }

#if ENABLE_SOCKET_IO
          {
               StateLock lock;
               if (socketSpectrumTransferActive) {
                    return;
               }
          }
#endif

          if (queueAutoCalibrationRequest()) {
               logPrintln("[CAL] Auto zero-offset calibration queued.");
          }

          const bool shouldCalibrate = tryBeginCalibrationRequest(online);
          if (shouldCalibrate) {
               if (!captureFrame1024()) {
                    setSensorState(false, false, 0, true);
                    logPrintln("[ADXL345] Read error during calibration; sensor marked offline.");
               }
               return;
          }

          const bool shouldCapture = tryBeginPeriodicCapture(online);
          if (!shouldCapture) {
               return;
          }

          if (!captureFrame1024()) {
               setSensorState(false, false, 0, true);
               logPrintln("[ADXL345] Read error; sensor marked offline.");
               return;
          }

          finishPeriodicCapture();
     }
