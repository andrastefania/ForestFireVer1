// PumpControl.cpp
#include "PumpControl.h"
#include "WaterSensor.h"
#include <Arduino.h>

#define PUMP_PIN 7

void initPump() {
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);
  initWaterSensor(); 
}

void startPump() {
    digitalWrite(PUMP_PIN, HIGH); 

  Serial.println("🚰 Pompa PORNITĂ");
}


void stopPump()
{
      digitalWrite(PUMP_PIN, LOW);
    Serial.println("🛑 Pompa oprită.");
}