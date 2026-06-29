#include <Arduino.h>
#include "DisplayManager.h"
#include "UIManager.h"

DisplayManager displayManager;
UIManager uiManager;

void setup() {
  Serial.begin(115200);
  delay(300);

  Serial.println();
  Serial.println("SpiritTalker booting...");

  if (!displayManager.begin()) {
    Serial.println("FATAL: Display initialization failed.");
    while (true) {
      delay(1000);
    }
  }

  uiManager.begin();
  uiManager.setStatus("Display initialized...");

  unsigned long bootStart = millis();
  while (millis() - bootStart < 1800) {
    displayManager.loop();
  }

  uiManager.showHomeScreen();
  Serial.println("SpiritTalker UI ready.");
}

void loop() {
  displayManager.loop();
}
