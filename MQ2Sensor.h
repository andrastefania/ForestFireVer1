// MQ2Sensor.h
#ifndef MQ2_SENSOR_H
#define MQ2_SENSOR_H

#define MQ2_THRESHOLD 700

void initMQ2();
int readMQ2();
bool isSmokeDetected();

#endif
