// FlameSensor.cpp
#include <Arduino.h>
#include "FlameSensor.h"

#define FLAME_PIN 2

void initFlame() {
  pinMode(FLAME_PIN, INPUT);
}

bool isFlameDetected() {
  return digitalRead(FLAME_PIN) == LOW; // LOW = flacără detectată
}
