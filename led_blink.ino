// Arduino LED Blinking System
// Author: Krishna Patil
// PRN: 202301070203
// Course: Project Management (2307476T)
// Date: November 2026

const int LED_PIN = 13;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);
  delay(1000);
}
