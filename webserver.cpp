#include "webserver.h"
#include "config.h"
#include "score.h"
#include "sensors.h"

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
extern "C" {
  #include <user_interface.h>
}

static ESP8266WebServer server(80);

// The page is fully static and lives in flash. All live values are fetched
// from /status by the browser, so no per-request HTML is built in RAM.
static const char PAGE_INDEX[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Scoreboard</title>
<style>
  body { font-family: system-ui, sans-serif; margin: 0; padding: 1rem;
         background: #111; color: #eee; }
  h1 { font-size: 1.4rem; }
  h2 { font-size: 1.1rem; margin-top: 1.5rem; border-bottom: 1px solid #333;
       padding-bottom: .3rem; }
  .score { display: flex; gap: 1rem; font-size: 2rem; font-weight: bold; }
  .green { color: #3c3; } .red { color: #e44; }
  button { font-size: 1rem; padding: .6rem 1rem; margin: .25rem; border: 0;
           border-radius: .4rem; background: #2a2a2a; color: #eee;
           cursor: pointer; }
  button:hover { background: #3a3a3a; }
  code { color: #9cf; }
  ul { padding-left: 1.2rem; }
  .muted { color: #888; }
</style>
</head>
<body>
  <h1>&#127942; Scoreboard by Maku</h1>

  <h2>Score</h2>
  <div class="score">
    <span class="green">Green: <span id="green">-</span></span>
    <span class="red">Red: <span id="red">-</span></span>
  </div>

  <h2>Change score</h2>
  <button onclick="act('addgreen')">+ Green</button>
  <button onclick="act('subtractgreen')">- Green</button>
  <button onclick="act('addred')">+ Red</button>
  <button onclick="act('subtractred')">- Red</button>
  <button onclick="act('resetall')">Reset</button>

  <h2>Sensors</h2>
  <p>Gas (MQ-2): <code id="gas">-</code></p>
  <p>Temperature (BMP280): <code id="temp">-</code> &deg;C</p>
  <p>Pressure (BMP280): <code id="pressure">-</code> hPa</p>

  <h2>System</h2>
  <p>Free heap: <code id="heap">-</code> KB</p>
  <p>Sketch: <code id="sketch">-</code> KB / <code id="flash">-</code> KB</p>

  <h2>Connected clients</h2>
  <ul id="clients"><li class="muted">-</li></ul>

<script>
function kb(bytes) { return (bytes / 1024).toFixed(2); }

async function refresh() {
  try {
    const d = await (await fetch('/status')).json();
    green.textContent = d.green;
    red.textContent = d.red;
    gas.textContent = d.gas;
    temp.textContent = d.bmp ? d.temp.toFixed(2) : 'n/a';
    pressure.textContent = d.bmp ? d.pressure.toFixed(2) : 'n/a';
    heap.textContent = kb(d.heapFree);
    sketch.textContent = kb(d.sketch);
    flash.textContent = kb(d.flashTotal);
    clients.innerHTML = d.clients.length
      ? d.clients.map(c => '<li>IP ' + c.ip + ' &mdash; MAC ' + c.mac + '</li>').join('')
      : '<li class="muted">none</li>';
  } catch (e) { /* keep last values on transient errors */ }
}

async function act(action) {
  await fetch('/' + action, { method: 'POST' });
  refresh();
}

window.addEventListener('load', refresh);
setInterval(refresh, 2000);
</script>
</body>
</html>)HTML";

static String connectedClientsJson() {
  String json = "[";
  struct station_info* st = wifi_softap_get_station_info();
  bool first = true;
  while (st) {
    IPAddress ip = IPAddress(st->ip.addr);
    char mac[18];
    snprintf(mac, sizeof(mac), "%02x:%02x:%02x:%02x:%02x:%02x",
             st->bssid[0], st->bssid[1], st->bssid[2],
             st->bssid[3], st->bssid[4], st->bssid[5]);
    if (!first) json += ',';
    first = false;
    json += "{\"ip\":\"" + ip.toString() + "\",\"mac\":\"" + String(mac) + "\"}";
    st = STAILQ_NEXT(st, next);
  }
  wifi_softap_free_station_info();
  json += "]";
  return json;
}

static void handleRoot() {
  server.send_P(200, "text/html", PAGE_INDEX);
}

static void handleStatus() {
  uint32_t sketch     = ESP.getSketchSize();
  uint32_t flashTotal = sketch + ESP.getFreeSketchSpace();

  String json;
  json.reserve(256);
  json  = "{";
  json += "\"green\":"     + String(scoreGreen());
  json += ",\"red\":"      + String(scoreRed());
  bool bmp = sensorBmpAvailable();
  json += ",\"bmp\":"      + String(bmp ? "true" : "false");
  json += ",\"gas\":"      + String(sensorReadGas(), 0);
  // Emit 0 (valid JSON) rather than NAN when the BMP280 is missing.
  json += ",\"temp\":"     + String(bmp ? sensorReadTemperature() : 0.0f, 2);
  json += ",\"pressure\":" + String(bmp ? sensorReadPressure() : 0.0f, 2);
  json += ",\"heapFree\":" + String(ESP.getFreeHeap());
  json += ",\"sketch\":"   + String(sketch);
  json += ",\"flashTotal\":" + String(flashTotal);
  json += ",\"clients\":"  + connectedClientsJson();
  json += "}";

  server.send(200, "application/json", json);
}

static void handleNotFound() {
  String message = "Page not found\n\n";
  message += "URI: " + server.uri() + "\n";
  message += "Method: " + String(server.method() == HTTP_GET ? "GET" : "POST") + "\n";
  server.send(404, "text/plain", message);
}

// Score actions: mutate state, then acknowledge. The browser refreshes its
// view from /status right after, so the response body itself is not needed.
static void sendOk() { server.send(204, "text/plain", ""); }

void webInit() {
  server.on("/",              HTTP_GET,  handleRoot);
  server.on("/status",        HTTP_GET,  handleStatus);
  server.on("/addgreen",      HTTP_POST, []{ scoreAddGreen();      sendOk(); });
  server.on("/addred",        HTTP_POST, []{ scoreAddRed();        sendOk(); });
  server.on("/subtractgreen", HTTP_POST, []{ scoreSubtractGreen(); sendOk(); });
  server.on("/subtractred",   HTTP_POST, []{ scoreSubtractRed();   sendOk(); });
  server.on("/resetall",      HTTP_POST, []{ scoreReset();         sendOk(); });
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println(F("HTTP server started."));
}

void webLoop() {
  server.handleClient();
}
