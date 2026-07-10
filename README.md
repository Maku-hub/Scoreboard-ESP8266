# 🏆 Scoreboard ESP8266

**Scoreboard for LED Matrix & WS2812B Strip controlled via IR Remote and Web Interface**

This project implements a fully functional scoreboard using an **ESP8266**, a **WS2812B LED strip**, an **8x32 LED matrix**, IR remote control, and multiple sensors. It is designed for sports, games, or events where you want a compact, customizable scoreboard with visual feedback and network access.

---

## Features

* Dual-team score tracking for Green and Red teams
* 8×32 WS2812B LED matrix display for real-time score and animations
* WS2812B LED strip used as a progress bar for each team
* Self-hosted HTTP server (no external internet connection required)
* Built-in WiFi access point with a web interface
    * Change scores directly from a browser
    * View temperature, pressure, and gas levels
    * Display connected clients and system information
* Real-time synchronization between the display, the IR remote and the web
  interface (the page polls `/status` and reflects remote presses live)
* Infrared remote control support for all major functions
* Adjustable brightness for both the LED matrix and strip
* Environmental data collection using BMP280 (temperature/pressure) and MQ-2 (gas) sensors
* Memory and flash usage monitoring for diagnostics
* Modular source split by responsibility, easy to extend

---

## Hardware Requirements

- ESP8266 module (NodeMCU, Wemos D1 Mini, etc.)
- WS2812B LED strip (up to 60 LEDs)
- 8x32 WS2812B LED matrix
- VS1838B IR receiver
- MQ-2 gas sensor
- BMP280 sensor
- IR remote control (any compatible with VS1838B)

> **Note:**
It is recommended to 3D print a mounting frame for the LED display.
You can find suitable models online by searching for **“8x32 LED Matrix Frame”**.

### Pin Connections

| Component            | ESP8266 pin | Notes                        |
|----------------------|-------------|------------------------------|
| WS2812B LED strip    | `D3`        | Data in                      |
| WS2812B LED matrix   | `D4`        | Data in                      |
| VS1838B IR receiver  | `D5`        | Signal                       |
| MQ-2 gas sensor      | `A0`        | Analog out                   |
| BMP280               | `D1`/`D2`   | I²C (SCL/SDA), address `0x76`|

See also `images/connections.png`. Pins are defined in [`config.h`](config.h).

---

## Software Requirements

- Arduino IDE (with ESP8266 board support installed)
- Libraries (install via Library Manager):
  - `Adafruit NeoPixel`
  - `Adafruit GFX Library`
  - `Adafruit NeoMatrix`
  - `Adafruit BMP280 Library`
  - `Adafruit Unified Sensor`
  - `IRremoteESP8266`

  (`ESP8266WiFi`, `ESP8266WebServer` and `Wire` ship with the ESP8266 core.)

---

## Project Structure

The firmware is split into small modules; headers act as the declarations so
the build does not depend on function ordering.

| File                     | Responsibility                              |
|--------------------------|---------------------------------------------|
| `Scoreboard-ESP8266.ino` | Arduino IDE entry point (empty on purpose)  |
| `scoreboard.cpp`         | `setup()`/`loop()`, access-point bring-up   |
| `config.h`               | Pins and tunable constants                  |
| `display.*`              | LED strip + matrix rendering                |
| `score.*`                | Game state (scores, brightness, on/off)     |
| `sensors.*`              | BMP280 + MQ-2 readings                       |
| `ir.*`                   | IR remote decoding and dispatch             |
| `webserver.*`            | HTTP access-point interface                 |

---

## Build & Upload

1. Clone or download this repository. Keep every `.cpp`/`.h` file and the
   `.ino` together in one folder (the folder name must match the `.ino`).
2. Open `Scoreboard-ESP8266.ino` in the Arduino IDE — the module files load
   automatically as additional tabs.
3. Install the libraries listed above.
4. (Optional) Change the WiFi credentials in [`config.h`](config.h)/`scoreboard.cpp`
   (`AP_SSID`, `AP_PASSWORD` — keep the password at least 8 characters).
5. Select your ESP8266 board and port, then upload.
6. Wire the hardware as shown below:
   ![connections](images/connections.png)

---

## Usage

1. Power on the device. The ESP8266 creates a WiFi access point named
   `Scoreboard` (password `winner1!` by default).
2. Connect and open the interface at `http://172.20.20.20`.
3. Control the scoreboard with the IR remote or the web interface:

| Button        | Action                          |
|---------------|---------------------------------|
| `*`           | Add point — **Green**           |
| `#`           | Add point — **Red**             |
| `LEFT`        | Remove point — Green            |
| `RIGHT`       | Remove point — Red              |
| `0`           | Reset scores                    |
| `UP` / `DOWN` | Increase / decrease brightness  |
| `OK`          | Re-render current score         |
| `1`           | Show split (white/red) pattern  |
| `8`           | Toggle the display on/off       |

---

## Notes

- Designed for **ESP8266 boards**; free heap and flash usage are shown in the
  web interface.
- The static HTML page is served from flash (`PROGMEM`); dynamic values are
  fetched from the `/status` JSON endpoint to keep RAM fragmentation low.
- IR debounce logic is included for the remote.
- The code is modular and serves as a base for more advanced scoreboards.
