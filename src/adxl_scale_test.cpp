#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t I2C_SDA_PIN = 12;        // D6
constexpr uint8_t I2C_SCL_PIN = 14;        // D5
constexpr uint8_t ADXL_CS_LEVEL_PIN = 5;   // D1, force HIGH for I2C
constexpr uint8_t ADXL_SDO_LEVEL_PIN = 4;  // D2, force LOW -> addr 0x53

constexpr uint8_t ADXL345_ADDR = 0x53;
constexpr uint8_t REG_DEVID = 0x00;
constexpr uint8_t REG_BW_RATE = 0x2C;
constexpr uint8_t REG_POWER_CTL = 0x2D;
constexpr uint8_t REG_DATA_FORMAT = 0x31;
constexpr uint8_t REG_DATAX0 = 0x32;
constexpr uint8_t REG_FIFO_CTL = 0x38;
constexpr float LSB_PER_G = 256.0f;
constexpr float G_MPS2 = 9.80665f;
constexpr size_t N = 512;

bool writeReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readReg(uint8_t reg, uint8_t &value) {
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)ADXL345_ADDR, 1) != 1) return false;
  value = Wire.read();
  return true;
}

bool readXYZ(int16_t &x, int16_t &y, int16_t &z) {
  uint8_t raw[6] = {0};
  Wire.beginTransmission(ADXL345_ADDR);
  Wire.write(REG_DATAX0);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)ADXL345_ADDR, 6) != 6) return false;
  for (uint8_t i = 0; i < 6; ++i) raw[i] = Wire.read();
  x = (int16_t)((raw[1] << 8) | raw[0]);
  y = (int16_t)((raw[3] << 8) | raw[2]);
  z = (int16_t)((raw[5] << 8) | raw[4]);
  return true;
}

void printRegs() {
  uint8_t devid = 0, bw = 0, df = 0, pwr = 0, fifo = 0;
  readReg(REG_DEVID, devid);
  readReg(REG_BW_RATE, bw);
  readReg(REG_DATA_FORMAT, df);
  readReg(REG_POWER_CTL, pwr);
  readReg(REG_FIFO_CTL, fifo);
  Serial.printf("REG DEVID=0x%02X  BW_RATE=0x%02X  DATA_FORMAT=0x%02X  POWER_CTL=0x%02X  FIFO_CTL=0x%02X\n", devid, bw, df, pwr, fifo);
  Serial.printf("FULL_RES=%u  RANGE_BITS=%u  expected scale=%.6f m/s2/LSB (%.1f LSB/g)\n",
                (df >> 3) & 1, df & 3, G_MPS2 / LSB_PER_G, LSB_PER_G);
}

void setupAdxl() {
  pinMode(ADXL_CS_LEVEL_PIN, OUTPUT);
  pinMode(ADXL_SDO_LEVEL_PIN, OUTPUT);
  digitalWrite(ADXL_CS_LEVEL_PIN, HIGH);
  digitalWrite(ADXL_SDO_LEVEL_PIN, LOW);
  delay(20);

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(400000UL);

  writeReg(REG_POWER_CTL, 0x00);
  writeReg(REG_BW_RATE, 0x0F);       // 3200 Hz ODR
  writeReg(REG_DATA_FORMAT, 0x0B);   // FULL_RES + +/-16g
  writeReg(REG_FIFO_CTL, 0x00);      // bypass FIFO for simple scale test
  writeReg(REG_POWER_CTL, 0x08);     // measure
  delay(50);
}

void sampleAndPrint() {
  float sx = 0, sy = 0, sz = 0;
  float sx2 = 0, sy2 = 0, sz2 = 0;
  int16_t minX = 32767, minY = 32767, minZ = 32767;
  int16_t maxX = -32768, maxY = -32768, maxZ = -32768;
  size_t ok = 0;

  uint32_t t0 = micros();
  for (size_t i = 0; i < N; ++i) {
    int16_t x = 0, y = 0, z = 0;
    if (!readXYZ(x, y, z)) continue;
    sx += x; sy += y; sz += z;
    sx2 += (float)x * x; sy2 += (float)y * y; sz2 += (float)z * z;
    if (x < minX) minX = x; if (x > maxX) maxX = x;
    if (y < minY) minY = y; if (y > maxY) maxY = y;
    if (z < minZ) minZ = z; if (z > maxZ) maxZ = z;
    ++ok;
    delay(2);
  }
  float fs = ok > 1 ? 1000000.0f * ok / (micros() - t0) : 0.0f;
  if (ok == 0) {
    Serial.println("READ ERROR: no samples");
    return;
  }

  float mx = sx / ok, my = sy / ok, mz = sz / ok;
  float stdx = sqrtf(max(0.0f, sx2 / ok - mx * mx));
  float stdy = sqrtf(max(0.0f, sy2 / ok - my * my));
  float stdz = sqrtf(max(0.0f, sz2 / ok - mz * mz));
  float gx = mx / LSB_PER_G, gy = my / LSB_PER_G, gz = mz / LSB_PER_G;
  float gnorm = sqrtf(gx * gx + gy * gy + gz * gz);

  uint8_t devid = 0, bw = 0, df = 0, pwr = 0, fifo = 0;
  readReg(REG_DEVID, devid);
  readReg(REG_BW_RATE, bw);
  readReg(REG_DATA_FORMAT, df);
  readReg(REG_POWER_CTL, pwr);
  readReg(REG_FIFO_CTL, fifo);

  const bool regOk = (devid == 0xE5) && (bw == 0x0F) && (df == 0x0B) && (pwr == 0x08) && (fifo == 0x00);
  const bool gravityOk = (gnorm >= 0.90f && gnorm <= 1.10f);
  const bool noiseOk = (stdx < 15.0f && stdy < 15.0f && stdz < 15.0f);
  const bool okAll = regOk && gravityOk && noiseOk;

  Serial.println("--- ADXL345 QUICK RESULT ---");
  Serial.printf("RESULT: %s\n", okAll ? "OK" : "FAIL");
  Serial.printf("REG: %s  DEVID=0x%02X BW=0x%02X FORMAT=0x%02X POWER=0x%02X FIFO=0x%02X\n",
                regOk ? "OK" : "FAIL", devid, bw, df, pwr, fifo);
  Serial.printf("GRAVITY: %s  norm=%.3fg (target 0.90..1.10g)\n", gravityOk ? "OK" : "FAIL", gnorm);
  Serial.printf("NOISE: %s  std_lsb X=%.1f Y=%.1f Z=%.1f (target <15)\n", noiseOk ? "OK" : "FAIL", stdx, stdy, stdz);
  Serial.printf("AXIS: X=%.3fg Y=%.3fg Z=%.3fg | raw X=%.1f Y=%.1f Z=%.1f LSB\n", gx, gy, gz, mx, my, mz);
  Serial.println("Meaning: OK = formula/scale usable. REG FAIL/READ ERROR = I2C/wiring/power unstable. GRAVITY FAIL while still = scale/config/sensor issue. NOISE FAIL while still = vibration/loose wire/bad contact.");

  if (!regOk) {
    Serial.println("Re-init ADXL345...");
    setupAdxl();
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("ADXL345 standalone scale test");
  setupAdxl();
  printRegs();
}

void loop() {
  sampleAndPrint();
  delay(2000);
}
