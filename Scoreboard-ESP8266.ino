// Scoreboard ESP8266 — Arduino IDE entry point.
//
// This file is intentionally empty: Arduino IDE requires a .ino matching the
// sketch folder name, but all of the firmware lives in the accompanying .cpp
// modules and is split by responsibility:
//
//   scoreboard.cpp  - setup()/loop() and access-point bring-up
//   config.h        - pins and tunable constants
//   display.*       - LED strip + matrix rendering
//   score.*         - game state (scores, brightness, on/off)
//   sensors.*       - BMP280 + MQ-2 readings
//   ir.*            - IR remote decoding and dispatch
//   webserver.*     - HTTP access-point interface
