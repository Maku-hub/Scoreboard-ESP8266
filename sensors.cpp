#include "sensors.h"
#include "config.h"

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>

static Adafruit_BMP280 bmp;
static bool bmpReady = false;

void sensorsInit() {
  bmpReady = bmp.begin(BMP280_I2C_ADDR);
  if (bmpReady) {
    Serial.println(F("BMP280 sensor initialized."));
  } else {
    Serial.println(F("BMP280 sensor not detected. Check wiring!"));
  }
}

bool sensorBmpAvailable() {
  return bmpReady;
}

float sensorReadGas() {
  return analogRead(MQ2_PIN);
}

float sensorReadTemperature() {
  if (!bmpReady) return NAN;
  return bmp.readTemperature();
}

float sensorReadPressure() {
  if (!bmpReady) return NAN;
  return bmp.readPressure() / 100.0F; // Pa -> hPa
}
