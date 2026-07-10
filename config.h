#pragma once
#include <Arduino.h>
#include <IPAddress.h>

// ---------------------------------------------------------------------------
// Hardware pins
// ---------------------------------------------------------------------------
#define MQ2_PIN         A0    // MQ-2 gas sensor (analog)
#define LED_STRIP_PIN   D3    // WS2812B LED strip
#define LED_MATRIX_PIN  D4    // WS2812B 8x32 LED matrix
#define IR_RECEIVE_PIN  D5    // VS1838B IR receiver

// ---------------------------------------------------------------------------
// LED strip / matrix geometry
// ---------------------------------------------------------------------------
#define STRIP_NUM_LEDS  60
#define MATRIX_WIDTH     32
#define MATRIX_HEIGHT     8

// ---------------------------------------------------------------------------
// Brightness
// ---------------------------------------------------------------------------
#define BRIGHTNESS_DEFAULT 128
#define BRIGHTNESS_STEP     16
#define BRIGHTNESS_MIN      16
#define BRIGHTNESS_MAX     255

// ---------------------------------------------------------------------------
// Access point
// NOTE: these credentials are compiled into the firmware. Change them here
// before flashing. Keep the password at least 8 characters (WPA2 requirement).
// ---------------------------------------------------------------------------
extern const char* AP_SSID;
extern const char* AP_PASSWORD;

// Static AP network configuration
extern const IPAddress AP_IP;
extern const IPAddress AP_GATEWAY;
extern const IPAddress AP_SUBNET;

// I2C address of the BMP280 sensor (named to avoid clashing with the
// BMP280_ADDRESS macro defined by the Adafruit library).
#define BMP280_I2C_ADDR 0x76
