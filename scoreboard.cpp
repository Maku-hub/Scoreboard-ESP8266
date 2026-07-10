#include <ESP8266WiFi.h>

#include "config.h"
#include "display.h"
#include "sensors.h"
#include "score.h"
#include "ir.h"
#include "webserver.h"

// ---------------------------------------------------------------------------
// Access-point configuration (declared in config.h)
// ---------------------------------------------------------------------------
const char* AP_SSID     = "Scoreboard";
const char* AP_PASSWORD = "winner1!";

const IPAddress AP_IP     (172, 20, 20, 20);
const IPAddress AP_GATEWAY(172, 20, 20, 1);
const IPAddress AP_SUBNET (255, 255, 255, 0);

void setup() {
  Serial.begin(115200);
  Serial.println();

  // Bring up the access point. softAPConfig() must run before softAP().
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(AP_IP, AP_GATEWAY, AP_SUBNET);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.print(F("Access point \""));
  Serial.print(AP_SSID);
  Serial.print(F("\" ready at "));
  Serial.println(WiFi.softAPIP());

  sensorsInit();   // BMP280 + MQ-2
  displayInit();   // strip + matrix
  scoreInit();     // reset state and render 0:0
  irInit();        // IR receiver
  webInit();       // HTTP server
}

void loop() {
  webLoop();
  irLoop();
}
