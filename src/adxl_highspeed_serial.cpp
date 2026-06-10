#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t I2C_SDA_PIN = 12;        // D6
constexpr uint8_t I2C_SCL_PIN = 14;        // D5
constexpr uint8_t ADXL_CS_LEVEL_PIN = 5;   // D1
constexpr uint8_t ADXL_SDO_LEVEL_PIN = 4;  // D2 -> addr 0x53
constexpr uint8_t ADXL345_ADDR = 0x53;
constexpr uint8_t REG_DEVID = 0x00;
constexpr uint8_t REG_BW_RATE = 0x2C;
constexpr uint8_t REG_POWER_CTL = 0x2D;
constexpr uint8_t REG_DATA_FORMAT = 0x31;
constexpr uint8_t REG_DATAX0 = 0x32;
constexpr uint8_t REG_FIFO_CTL = 0x38;
constexpr float LSB_PER_G = 256.0f;
constexpr float G_MPS2 = 9.80665f;
constexpr float ADXL_GAIN_X = 1.24f;
constexpr float ADXL_GAIN_Y = 1.19f;
constexpr float ADXL_GAIN_Z = 1.66f;
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t SAMPLE_HZ = 100;
constexpr uint32_t SAMPLE_PERIOD_US = 1000000UL / SAMPLE_HZ;

uint32_t seqNo = 0;
uint32_t nextSampleUs = 0;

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

void setupAdxl() {
  pinMode(ADXL_CS_LEVEL_PIN, OUTPUT);
  pinMode(ADXL_SDO_LEVEL_PIN, OUTPUT);
  digitalWrite(ADXL_CS_LEVEL_PIN, HIGH);
  digitalWrite(ADXL_SDO_LEVEL_PIN, LOW);
  delay(20);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(400000UL);
  writeReg(REG_POWER_CTL, 0x00);
  writeReg(REG_BW_RATE, 0x0A);       // 100 Hz ODR
  writeReg(REG_DATA_FORMAT, 0x0B);   // FULL_RES + +/-16g
  writeReg(REG_FIFO_CTL, 0x00);      // bypass
  writeReg(REG_POWER_CTL, 0x08);     // measure
  delay(50);
}

void printHeader() {
  uint8_t devid=0,bw=0,df=0,pwr=0,fifo=0;
  readReg(REG_DEVID,devid); readReg(REG_BW_RATE,bw); readReg(REG_DATA_FORMAT,df); readReg(REG_POWER_CTL,pwr); readReg(REG_FIFO_CTL,fifo);
  Serial.printf("#ADXL_HIGH_SPEED baud=%lu sample_hz=%lu scale_mps2_per_lsb=%.6f gain_x=%.3f gain_y=%.3f gain_z=%.3f\n",
                (unsigned long)SERIAL_BAUD, (unsigned long)SAMPLE_HZ, G_MPS2 / LSB_PER_G,
                ADXL_GAIN_X, ADXL_GAIN_Y, ADXL_GAIN_Z);
  Serial.printf("#REG devid=0x%02X bw=0x%02X format=0x%02X power=0x%02X fifo=0x%02X\n", devid,bw,df,pwr,fifo);
  Serial.println("#CSV ADXL,seq,ms,raw_x,raw_y,raw_z,ax_mps2,ay_mps2,az_mps2");
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(500);
  setupAdxl();
  printHeader();
  nextSampleUs = micros();
}

void loop() {
  const uint32_t now = micros();
  if ((int32_t)(now - nextSampleUs) < 0) return;
  nextSampleUs += SAMPLE_PERIOD_US;

  int16_t x=0,y=0,z=0;
  if (!readXYZ(x,y,z)) {
    Serial.printf("ERR,%lu,%lu\n", (unsigned long)seqNo++, (unsigned long)millis());
    setupAdxl();
    return;
  }
  const float s = G_MPS2 / LSB_PER_G;
  Serial.printf("ADXL,%lu,%lu,%d,%d,%d,%.4f,%.4f,%.4f\n",
                (unsigned long)seqNo++, (unsigned long)millis(),
                x, y, z, x*s*ADXL_GAIN_X, y*s*ADXL_GAIN_Y, z*s*ADXL_GAIN_Z);
}
