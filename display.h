#pragma once
#include <Arduino.h>

// Owns the WS2812B LED strip and 8x32 matrix. All rendering goes through here
// so no other module touches the pixels directly.

void displayInit();

// Apply a new brightness (0-255) to both the strip and the matrix. Callers must
// re-render afterwards for the change to become visible.
void displaySetBrightness(uint8_t brightness);

// Draw the score: a green bar growing from the left, a red bar from the right,
// and the "green:red" number centered on the matrix.
void displayRenderScore(int greenCount, int redCount);

// Center a short text on the matrix (used for the score).
void displayShowText(const String& text);

// Turn every pixel off (strip + matrix).
void displayOff();

// Decorative split pattern: top half white, bottom half red.
void displayAnimationSplit();
