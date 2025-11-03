#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <IRremoteESP8266.h>
extern "C" {
  #include <user_interface.h>
}
#include <IRrecv.h>
#include <IRutils.h>

// WiFi credentials
const char* ssid = "Scoreboard";
const char* password = "winner1!";

// Web server running on port 80
ESP8266WebServer server(80);

// Sensor setup
#define MQ2_PIN A0       // MQ-2 sensor analog pin
Adafruit_BMP280 bmp;     // BMP280 pressure sensor object

// LED Strip setup
#define LED_STRIP_PIN D3      // Pin for WS2812B LED strip
#define STRIP_NUM_LEDS 60     // Number of LEDs in the strip
Adafruit_NeoPixel strip = Adafruit_NeoPixel(STRIP_NUM_LEDS, LED_STRIP_PIN, NEO_GRB + NEO_KHZ800);

// LED Matrix setup
#define LED_MATRIX_PIN D4
Adafruit_NeoMatrix matrix = Adafruit_NeoMatrix(32, 8, LED_MATRIX_PIN,
  NEO_MATRIX_BOTTOM + NEO_MATRIX_RIGHT +
  NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG,
  NEO_GRB + NEO_KHZ800);

// IR Receiver setup
#define IR_RECEIVE_PIN D5      // IR receiver pin
IRrecv irrecv(IR_RECEIVE_PIN);
decode_results results;

// Mapping IR codes to button names
struct Button {
  String name;
  String code;
};

// IR button codes and their corresponding names
Button irButtons[] = {
  {"1", "ffa25d"},
  {"2", "ff629d"},
  {"3", "ffe21d"},
  {"4", "ff22dd"},
  {"5", "ff02fd"},
  {"6", "ffc23d"},
  {"7", "ffe01f"},
  {"8", "ffa857"},
  {"9", "ff906f"},
  {"0", "ff9867"},
  {"*", "ff6897"},
  {"#", "ffb04f"},
  {"UP", "ff18e7"},
  {"DOWN", "ff4ab5"},
  {"LEFT", "ff10ef"},
  {"RIGHT", "ff5aa5"},
  {"OK", "ff38c7"}
};

int brightness = 128;

// Variables to keep track of LED indices and scores
int greenIndex = 0;  // Index for green LEDs (front)
int redIndex = STRIP_NUM_LEDS - 1;  // Index for red LEDs (back)

String currentScore = "0:0";  // Score string

int greenCount = 0; // Green LED count
int redCount = 0;   // Red LED count

String lastIrCode = ""; // Last IR code received
String lastIrButton = ""; // Last IR button name pressed
unsigned long lastIrTime = 0; // Last IR signal timestamp
const unsigned long debounceDelay = 100; // IR debounce delay in ms

bool ledsOff = false; // Flag to track if LEDs are off

// Function to read the IR signal and decode it
void readIRSignal() {
  if (irrecv.decode(&results)) {  // If IR signal is received
    // Check for debounce delay
    if (millis() - lastIrTime > debounceDelay) {
      String receivedCode = String(results.value, HEX); // Convert IR code to string
      bool validCode = false; // Flag to check if IR code is valid
      // Loop through all mapped button codes
      for (int i = 0; i < sizeof(irButtons) / sizeof(irButtons[0]); i++) {
        if (receivedCode == irButtons[i].code) {  // Check if the code matches
          lastIrCode = receivedCode;
          lastIrButton = irButtons[i].name;
          validCode = true;
          break;
        }
      }
      // If valid code, update the score and LED strip
      if (validCode) {
        lastIrTime = millis();  // Update IR time
        irrecv.resume();  // Ready to receive next signal
        Serial.println("Received IR Code: " + lastIrButton + " (" + lastIrCode + ")");
        // Handle different IR codes for buttons
        if (lastIrCode == "ff6897") { // * button
          addGreen();
        } else if (lastIrCode == "ffb04f") { // # button
          addRed();
        } else if (lastIrCode == "ff9867") { // 0 button
          resetAll();
        } else if (lastIrCode == "ff10ef") { // LEFT button
          subtractGreen();
        } else if (lastIrCode == "ff5aa5") { // RIGHT button
          subtractRed();
        } else if (lastIrCode == "ff18e7") { // UP button
          increaseBrightness();
        } else if (lastIrCode == "ff4ab5") { // DOWN button
          decreaseBrightness();
        } else if (receivedCode == "ffa25d") { // 1 button
          displayAnimation1();
        } else if (lastIrCode == "ffa857") { // 8 button
          if (ledsOff == false) {
            setStripColor(strip, STRIP_NUM_LEDS, 0, 0, 0);
            matrix.clear();
            matrix.show();
          }
        } else if (lastIrCode == "ff38c7") { // OK button
          refreshScore();
        }
      } else {
        irrecv.resume();  // Resume receiving IR signals if not a valid code
      }
    } else {
      irrecv.resume();  // Resume receiving IR signals if debounce delay not passed
    }
  }
}

// Set all LEDs on the strip to a specific color
void setStripColor(Adafruit_NeoPixel& stripObject, int numLeds, uint8_t red, uint8_t green, uint8_t blue) {
  for (int i = 0; i < numLeds; i++) {
    stripObject.setPixelColor(i, stripObject.Color(red, green, blue)); // Set color of each LED
  }
  stripObject.show();  // Update the strip
}

// Display centered text on the LED matrix
void displayCenteredText(const String &text) {
  matrix.clear();  // Clear the matrix before displaying new text

  // Calculate width of the entire text (each character is roughly 6 pixels wide)
  int textWidth = text.length() * 6;

  // Adjust x to center the text
  int x = (matrix.width() - textWidth) / 2;

  // Set text color (white in this case)
  matrix.setTextColor(matrix.Color(255, 255, 255));

  // Display the text on the matrix at the calculated x position
  matrix.setCursor(x, 0);  // Start drawing the text at (x, 0)
  matrix.print(text);  // Print the text on the matrix
  matrix.show();  // Update the matrix
}

// Get the list of connected clients
String getConnectedClients() {
  struct station_info *stationList = wifi_softap_get_station_info();
  String clientInfo = "<ul>";

  while (stationList) {
    IPAddress ip = IPAddress(stationList->ip.addr); // Get IP address of the client
    uint8_t *mac = stationList->bssid;             // Get MAC address of the client

    clientInfo += "<li>IP: " + ip.toString() + ", MAC: " +
                  String(mac[0], HEX) + ":" + String(mac[1], HEX) + ":" +
                  String(mac[2], HEX) + ":" + String(mac[3], HEX) + ":" +
                  String(mac[4], HEX) + ":" + String(mac[5], HEX) + "</li>";

    stationList = STAILQ_NEXT(stationList, next); // Go to the next client
  }

  clientInfo += "</ul>";
  wifi_softap_free_station_info(); // Free the memory used by the list
  return clientInfo;
}

// Handle the root page request (for web interface)
void handleRoot() {
  String connectedClients = getConnectedClients(); // Get the list of connected clients

  float mq2Value = analogRead(MQ2_PIN);  // Read the MQ-2 gas sensor value
  float temperature = bmp.readTemperature();  // Read temperature from BMP280
  float pressure = bmp.readPressure() / 100.0F;  // Read pressure from BMP280

  // Calculate memory and flash usage
  int freeHeap = ESP.getFreeHeap();
  int totalHeap = 81920; // Total heap memory for ESP8266
  int usedHeap = totalHeap - freeHeap;
  int sketchSize = ESP.getSketchSize();
  int totalFlash = sketchSize + ESP.getFreeSketchSpace();

  // Convert to KB for easier readability
  float usedHeapKB = (float)usedHeap / 1024.0;
  float totalHeapKB = (float)totalHeap / 1024.0;
  float sketchSizeKB = (float)sketchSize / 1024.0;
  float totalFlashKB = (float)totalFlash / 1024.0;

  String html = "<!DOCTYPE html><html><head><title>Scoreboard</title></head><body>";
  html += "<h1>Scoreboard by Maku</h1>";
  html += "<hr>";
  html += "<br>";
  html += "<h2>Sensors Data</h2>";
  html += "<p><b>Gas Level (MQ-2):</b> " + String(mq2Value) + "</p>";
  html += "<p><b>Temperature (BMP280):</b> " + String(temperature, 2) + " &deg;C</p>";
  html += "<p><b>Pressure (BMP280):</b> " + String(pressure, 2) + " hPa</p>";
  html += "<br>";
  html += "<h2>Scoring status</h2>";
  html += "<p><b>Green Team:</b> " + String(greenCount) + "</p>";
  html += "<p><b>Red Team:</b> " + String(redCount) + "</p>";
  // Buttons to increment scores for Green and Red teams
  html += "<br>";
  html += "<h2>Change Score</h2>";
  html += "<button onclick=\"updateScore('addgreen')\">Increase Green Team</button>";
  html += "<button onclick=\"updateScore('addred')\">Increase Red Team</button>";
  html += "<button onclick=\"updateScore('subtractgreen')\">Subtract Green Team</button>";
  html += "<button onclick=\"updateScore('subtractred')\">Subtract Red Team</button>";
  html += "<button onclick=\"updateScore('resetall')\">Reset</button>";
  html += "<br>";
  html += "<h2>System Info</h2>";
  html += "<p><b>RAM Usage:</b> " + String(usedHeapKB, 2) + " KB / " + String(totalHeapKB, 2) + " KB</p>";
  html += "<p><b>Flash Usage:</b> " + String(sketchSizeKB, 2) + " KB / " + String(totalFlashKB, 2) + " KB</p>";
  html += "<br>";
  // Display connected clients
  html += "<h2>Connected Clients</h2>";
  html += connectedClients;
  // JavaScript to handle button clicks via AJAX
  html += "<script>";
  html += "function updateScore(team) {";
  html += "  fetch('/' + team, { method: 'POST' })";
  html += "    .then(response => response.text())";
  html += "    .then(data => {";
  html += "      document.body.innerHTML = data;";
  html += "    });";
  html += "}";
  html += "</script>";
  html += "</body></html>";

  server.send(200, "text/html", html);  // Send the HTML page to the client
}

void refreshScore() {
  for (int i = 0; i < greenIndex; i++) {
      strip.setPixelColor(i, strip.Color(0, 255, 0)); // Green
  }
  for (int i = STRIP_NUM_LEDS - 1; i >= redIndex; i--) {
      strip.setPixelColor(i, strip.Color(255, 0, 0)); // Red
  }
  strip.show();
  currentScore = String(greenCount) + ":" + String(redCount); // Update score
  displayCenteredText(currentScore); // Display score on matrix
  handleRoot(); // Re-render the root page
}

void addGreen() {
  if (greenIndex < STRIP_NUM_LEDS) {
    strip.setPixelColor(greenIndex, strip.Color(0, 255, 0));  // Turn on a green LED
    greenIndex++;
    greenCount++;
    strip.show();
    currentScore = String(greenCount) + ":" + String(redCount); // Update score
    displayCenteredText(currentScore); // Display score on matrix
    handleRoot(); // Re-render the root page
  }
}

void addRed() {
  if (redIndex >= 0) {
    strip.setPixelColor(redIndex, strip.Color(255, 0, 0));  // Turn on a red LED
    redIndex--;
    redCount++;
    strip.show();
    currentScore = String(greenCount) + ":" + String(redCount); // Update score
    displayCenteredText(currentScore); // Display score on matrix
    handleRoot(); // Re-render the root page
  }
}

void subtractGreen() {
  if (greenIndex < STRIP_NUM_LEDS && greenCount > 0) {
    strip.setPixelColor(greenIndex - 1, strip.Color(0, 0, 0));  // Turn off a green LED
    greenIndex--;
    greenCount--;
    strip.show();
    currentScore = String(greenCount) + ":" + String(redCount); // Update score
    displayCenteredText(currentScore); // Display score on matrix
    handleRoot(); // Re-render the root page
  }
}

void subtractRed() {
  if (redIndex >= 0 && redCount > 0) {
    strip.setPixelColor(redIndex + 1, strip.Color(0, 0, 0));  // Turn off a red LED
    redIndex++;
    redCount--;
    strip.show();
    currentScore = String(greenCount) + ":" + String(redCount); // Update score
    displayCenteredText(currentScore); // Display score on matrix
    handleRoot(); // Re-render the root page
  }
}

void resetAll() {
  setStripColor(strip, STRIP_NUM_LEDS, 0, 0, 0);  // Turn off all LEDs
  greenIndex = 0;  // Reset indices and counts
  redIndex = STRIP_NUM_LEDS - 1;
  greenCount = 0;
  redCount = 0;
  currentScore = "0:0";  // Reset score
  displayCenteredText(currentScore); // Display score on matrix
  brightness = 128;
  applyBrightness();
  handleRoot(); // Re-render the root page
}

void increaseBrightness() {
  if (brightness < 255) {
    brightness += 16; // Adjust increment as needed
    if (brightness > 255) brightness = 255;
    applyBrightness();
  }
}

void decreaseBrightness() {
  if (brightness > 16) {
    brightness -= 16; // Adjust decrement as needed
    if (brightness < 0) brightness = 0;
    applyBrightness();
  }
}

// Apply the brightness to the matrix and strip
void applyBrightness() {
  matrix.setBrightness(brightness);
  strip.setBrightness(brightness);
  matrix.show();
  strip.show();
}

// Handle 404 errors
void handleNotFound() {
  String message = "Page not found\n\n";
  message += "URI: " + server.uri() + "\n";
  message += "Method: " + String(server.method() == HTTP_GET ? "GET" : "POST") + "\n";
  message += "Arguments: " + String(server.args()) + "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";  // Display arguments
  }
  server.send(404, "text/plain", message);  // Send 404 error
}

// Display 4x32 white on the top and 4x32 red on the bottom
void displayAnimation1() {
  matrix.clear();

  // Set the upper half (first 4 rows) to white
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < matrix.width(); col++) {
      matrix.drawPixel(col, row, matrix.Color(255, 255, 255)); // White color
    }
  }

  // Set the lower half (next 4 rows) to red
  for (int row = 4; row < 8; row++) {
    for (int col = 0; col < matrix.width(); col++) {
      matrix.drawPixel(col, row, matrix.Color(255, 0, 0)); // Red color
    }
  }

  matrix.show();
}

void setup() {
  Serial.begin(115200);  // Start serial communication

  WiFi.softAP(ssid, password);  // Set up WiFi access point
  WiFi.softAPConfig(IPAddress(172, 20, 20, 20), IPAddress(172, 20, 20, 1), IPAddress(255, 255, 255, 0)); // Configure IP
  Serial.println("WiFi setup complete.");

  // Initialize the BMP280 sensor
  if (!bmp.begin(0x76)) {
    Serial.println("BMP280 sensor not detected. Check wiring!");
  } else {
    Serial.println("BMP280 sensor initialized.");
  }

  strip.begin();  // Initialize LED strip
  strip.setBrightness(brightness); // Set brightness level (0-255)
  setStripColor(strip, STRIP_NUM_LEDS, 0, 0, 0);  // Set initial color of the strip to off

  matrix.begin();  // Initialize LED matrix
  matrix.clear();  // Clear matrix
  matrix.setBrightness(brightness);  // Set brightness level (0-255)
  displayCenteredText(currentScore);  // Display initial score

  irrecv.enableIRIn();  // Start IR receiver

  // Define routes
  server.on("/", handleRoot);  // Handle root page
  server.on("/addgreen", HTTP_POST, addGreen);  // Handle Green team score increment
  server.on("/addred", HTTP_POST, addRed);  // Handle Red team score increment
  server.on("/subtractgreen", HTTP_POST, subtractGreen);
  server.on("/subtractred", HTTP_POST, subtractRed);
  server.on("/resetall", HTTP_POST, resetAll);
  server.onNotFound(handleNotFound);  // Handle 404 errors

  server.begin();  // Start the web server
  Serial.println("HTTP server started.");
}

void loop() {
  server.handleClient();  // Handle client requests
  readIRSignal();  // Check for IR signal
}
