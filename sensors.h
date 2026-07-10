#pragma once
#include <Arduino.h>

// BMP280 (temperature/pressure) and MQ-2 (gas) sensors.

void  sensorsInit();
bool  sensorBmpAvailable();      // false if the BMP280 was not detected
float sensorReadGas();           // raw MQ-2 analog reading (0-1023)
float sensorReadTemperature();   // degrees Celsius (NAN if BMP unavailable)
float sensorReadPressure();      // hPa (NAN if BMP unavailable)
