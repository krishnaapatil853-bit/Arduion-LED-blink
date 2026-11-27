// LED Blinking - Version 1 (Buggy)
// Author: [Your Name]
// Date: November 2026
// Description: Basic LED blink using Arduino Uno

#define LED_PIN 13   // Bug #1: Should use const int, not #define for type safety
int blinkDelay = 500;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);  // Bug #2: Serial initialized but never used properly
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(blinkDelay);           // Bug #3: Blocking delay freezes entire MCU
  digitalWrite(LED_PIN, LOW);
  delay(blinkDelay);           // Bug #4: No way to adjust blink rate at runtime

  // Bug #5: No watchdog / status feedback if LED stops responding
  // Bug #6: Magic number - blinkDelay hardcoded, not defined as named constant
}
