#pragma once
#include <Arduino.h>

// Owns the game state (scores, brightness, on/off) and keeps the display in
// sync. These functions never touch the web server or the network, so they are
// safe to call from both the IR handler and the HTTP handlers.

void scoreInit();

void scoreAddGreen();
void scoreAddRed();
void scoreSubtractGreen();
void scoreSubtractRed();
void scoreReset();
void scoreRefresh();            // re-render the current state to the display

void scoreIncreaseBrightness();
void scoreDecreaseBrightness();

void scoreToggleLeds();         // blank the display / restore it (on-off toggle)

int  scoreGreen();
int  scoreRed();
int  scoreBrightness();
bool scoreLedsOff();
