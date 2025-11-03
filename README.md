# 🏆 Scoreboard ESP8266

**Scoreboard for LED Matrix & WS2812B Strip controlled via IR Remote and Web Interface**

This project implements a fully functional scoreboard using an **ESP8266**, a **WS2812B LED strip**, an **8x32 LED matrix**, IR remote control, and multiple sensors. It is designed for sports, games, or events where you want a compact, customizable scoreboard with visual feedback and network access.

---

## Features

* Dual-team score tracking for Green and Red teams
* 8×32 WS2812B LED matrix display for real-time score and animations
* WS2812B LED strip used as a progress indicator for each team
* Self-hosted HTTP server (no external internet connection required)
* Built-in WiFi access point with a web interface
    * Change scores directly from a browser
    * View temperature, pressure, and gas levels
    * Display connected clients and system information
* Infrared remote control support for all major functions
* Adjustable brightness for both the LED matrix and strip
* Environmental data collection using BMP280 (temperature/pressure) and MQ-2 (gas) sensors
* Real-time synchronization between display and web interface
* Memory and flash usage monitoring for performance diagnostics
* Expandable design that serves as a base for more complex scoreboard applications
* Compatible with Python 3.11 or higher for potential external control or automation

---

## Hardware Requirements

- ESP8266 module (NodeMCU, Wemos D1 Mini, etc.)
- WS2812B LED strip (up to 60 LEDs recommended)
- 8x32 WS281B LED matrix
- VS1838B IR receiver
- MQ-2 gas sensor
- BMP280 sensor
- Optional: HW-040 module for additional IR functions
- IR remote control (any compatible with VS1838B)

> **Note:**  
It is recommended to 3D print a mounting frame for the LED display (which will fit the whole thing).  
You can find suitable models online by searching for **“8x32 LED Matrix Frame”**.

---

## Software Requirements

- Arduino IDE
- ESP8266 board support installed
- Libraries:
  - `ESP8266WiFi`
  - `ESP8266WebServer`
  - `Wire`
  - `Adafruit_Sensor`
  - `Adafruit_BMP280`
  - `Adafruit_NeoPixel`
  - `Adafruit_GFX`
  - `Adafruit_NeoMatrix`
  - `IRremoteESP8266`

---

## Usage

1. Connect the ESP8266 to your computer via USB.
2. Open the project in Arduino IDE.
3. Install required libraries (via Library Manager).
4. Configure WiFi credentials if needed (`ssid` and `password` in the code).
5. Upload the program to your ESP8266.
6. Connect the hardware as follows:  
    ![connections](images/connections.png)
7. Power on the device. ESP8266 will create a WiFi access point named `Scoreboard`.
8. Access the scoreboard interface via a web browser at `http://172.20.20.20`.
9. Use IR remote or web interface to control the scoreboard:
   - `*` → Add point for GREEN team
   - `#` → Add point for RED team
   - `0` → Reset all scores
   - `LEFT` → Remove point from GREEN team
   - `RIGHT` → Remove point from RED team
   - `UP/DOWN` → Increase/Decrease brightness
   - `OK` → Show current score on matrix
   - Numeric buttons (`1-6`) → Trigger animations (currently implemented example on `1`)
   - `8` → Power off LEDs

---

## Notes

- Designed for **ESP8266 boards**; memory and flash usage are shown in the web interface.
- Scoreboard is **modular**: the code can serve as a base for more advanced or specialized requirements.
- Debounce logic included for IR remote signals.
- Web interface provides real-time monitoring of sensor values and connected clients.

---

## Links

- GitHub Repository: [https://github.com/Maku-hub/](https://github.com/Maku-hub/)
