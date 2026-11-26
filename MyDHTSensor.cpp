#include "MyDHTSensor.h"
#include <DHT.h>

#define DHTPIN A0        // Pinul unde e conectat senzorul
#define DHTTYPE DHT11    // Tipul senzorului

DHT dht(DHTPIN, DHTTYPE);

void initDHT() {
  dht.begin();
}

float readTemperature() {
  return dht.readTemperature();
}
