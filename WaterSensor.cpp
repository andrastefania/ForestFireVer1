#include "WaterSensor.h"
#include <Arduino.h>

#define WATER_SENSOR_PIN A2
#define WATER_THRESHOLD 300

void initWaterSensor() {
  pinMode(WATER_SENSOR_PIN, INPUT);
}

int readWaterLevel() {
  return analogRead(WATER_SENSOR_PIN);
}

bool isWaterAvailable() {
  return readWaterLevel() >= WATER_THRESHOLD;
}
