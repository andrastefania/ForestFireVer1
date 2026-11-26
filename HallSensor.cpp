// HallSensor.cpp
#include "HallSensor.h"
#include <Arduino.h>

#define HALL_PIN 3
#define RAZA_METRI 0.14         // Raza elicei în metri

volatile int rotatii = 0;
unsigned long startTimp = 0;

void initHall() {
  //pinMode(HALL_PIN, INPUT);
  pinMode(HALL_PIN, INPUT_PULLUP);  // ✅ FOARTE IMPORTANT

}

bool isMagneticFieldDetected() {
  return digitalRead(HALL_PIN) == LOW;
}

void detectieMagnet() {
  rotatii++;
}
 
void startWindMeasurement() {
  rotatii = 0;
  startTimp = millis();
  attachInterrupt(digitalPinToInterrupt(HALL_PIN), detectieMagnet, FALLING);

  //attachInterrupt(digitalPinToInterrupt(HALL_PIN), detectieMagnet, RISING);
}

void calculateWindSpeed() {
  detachInterrupt(digitalPinToInterrupt(HALL_PIN));

  float durataSecunde = (millis() - startTimp) / 1000.0;
  float frecventa = rotatii / durataSecunde;
  float viteza_ms = 2 * 3.1416 * RAZA_METRI * frecventa;
  float viteza_kmh = viteza_ms * 3.6;

  Serial.println("🌬 Viteza estimata a vantului:");
  Serial.print("  ➤ Rotații: "); Serial.println(rotatii);
  Serial.print("  ➤ Frecvență: "); Serial.print(frecventa); Serial.println(" rot/s");
  Serial.print("  ➤ Viteză: "); Serial.print(viteza_ms); Serial.print(" m/s | ");
  Serial.print(viteza_kmh); Serial.println("km/h");
}