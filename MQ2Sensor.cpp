// // MQ2Sensor.cpp
// #include "MQ2Sensor.h"
// #include <Arduino.h>

// #define MQ2_PIN A1

// void initMQ2() {
//   // Nimic de inițializat
// }

// int readMQ2() {
//   int sum = 0;
//   for (int i = 0; i < 20; i++) {
//     sum += analogRead(MQ2_PIN);
//     delay(20);
//   }
//   return sum / 20;
// }

#include "MQ2Sensor.h"
#include <Arduino.h>

#define MQ2_PIN A1
#define MQ2_THRESHOLD 650
//#define MQ2_THRESHOLD 175

void initMQ2() {
  // Nimic de inițializat
}

int readMQ2() {
  int sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(MQ2_PIN);
    delay(20);
  }
  return sum / 20;
}

bool isSmokeDetected() {
  int mq2 = readMQ2();
  return mq2 > MQ2_THRESHOLD;
}