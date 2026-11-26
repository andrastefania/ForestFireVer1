// HallSensor.h
#ifndef HALL_SENSOR_H
#define HALL_SENSOR_H

void initHall();
bool isMagneticFieldDetected();

void startWindMeasurement();       // pornește numărarea rotațiilor
void calculateWindSpeed();         // oprește și calculează viteza



#endif
