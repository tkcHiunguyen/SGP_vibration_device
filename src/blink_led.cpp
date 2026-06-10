#include <Arduino.h>

// Simple standalone LED blink test firmware.
// Built via dedicated PlatformIO environments:
// - esp8266-blink

#if defined(LED_BUILTIN)
constexpr uint8_t kLedPin = LED_BUILTIN;
#else
constexpr uint8_t kLedPin = 2;   // ESP-12E onboard LED (usually D4)
#endif

constexpr uint32_t kBlinkIntervalMs = 500;

void setup() {
  pinMode(kLedPin, OUTPUT);
  Serial.begin(115200);
  delay(50);
  Serial.println();
  Serial.printf("[BLINK] LED test started on pin %u\n", static_cast<unsigned>(kLedPin));
}

void loop() {
  digitalWrite(kLedPin, HIGH);
  delay(kBlinkIntervalMs);
  digitalWrite(kLedPin, LOW);
  delay(kBlinkIntervalMs);
}
