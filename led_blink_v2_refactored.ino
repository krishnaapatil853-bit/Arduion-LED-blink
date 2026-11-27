// LED Blinking - Version 2 (AI-Refactored, Non-Blocking)
// Author: [Your Name]
// Refactored with AI assistance (ChatGPT)
// Date: November 2026
// Description: Non-blocking LED blink using millis() — frees MCU for other tasks

// Fix #1: Use const int for type safety
const int LED_PIN = 13;
const int STATUS_LED = 12;          // Secondary status indicator

// Fix #6: Named constant for blink interval
const unsigned long BLINK_INTERVAL = 500;  // ms

unsigned long previousMillis = 0;   // Tracks last blink time
bool ledState = LOW;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);

  // Fix #2: Serial properly initialized and used for status feedback
  Serial.begin(9600);
  Serial.println("LED Blink System Initialized");
  Serial.print("Blink Interval: ");
  Serial.print(BLINK_INTERVAL);
  Serial.println(" ms");
}

void loop() {
  unsigned long currentMillis = millis();

  // Fix #3 & #4: Non-blocking blink using millis() — MCU remains free
  if (currentMillis - previousMillis >= BLINK_INTERVAL) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);

    // Fix #5: Serial feedback as basic health/watchdog log
    Serial.print("[");
    Serial.print(currentMillis);
    Serial.print(" ms] LED: ");
    Serial.println(ledState ? "ON" : "OFF");
  }

  // MCU is now free to handle other tasks here (sensors, comms, etc.)
  handleOtherTasks();
}

void handleOtherTasks() {
  // Placeholder: read sensor, process UART, update display, etc.
  // This runs every loop() iteration without being blocked by delay()
}
