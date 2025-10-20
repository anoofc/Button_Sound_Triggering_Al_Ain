#define DEBUG      0
#define SWITCH_PIN D2
#define DEBOUNCE_DELAY 100  // milliseconds 
#include <Arduino.h>

bool lastSwitchState = 0;
uint32_t lastMillis = 0;

void setup() {
  Serial.begin(115200);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  if (DEBUG) { Serial.println("Initializing..."); }
}

void loop() {
  bool switchState = digitalRead(SWITCH_PIN);
  if (switchState == LOW && lastSwitchState == HIGH && (millis() - lastMillis) > DEBOUNCE_DELAY) {
    if (DEBUG) { Serial.println("Button Pressed!"); }
    Serial.println('A');  // Send character 'A' over Serial
    lastSwitchState = LOW;
    lastMillis = millis();
  } else if (switchState == HIGH && lastSwitchState == LOW && (millis() - lastMillis) > DEBOUNCE_DELAY) {
    lastSwitchState = HIGH;
    Serial.println('B');  // Send character 'A' over Serial
    lastMillis = millis();
    if (DEBUG) { Serial.println("Button Released!"); }
  }
}

