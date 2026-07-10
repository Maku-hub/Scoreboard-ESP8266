#include "display.h"
#include "config.h"

#include <Adafruit_NeoPixel.h>
#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>

// Progress-bar strip
static Adafruit_NeoPixel strip(STRIP_NUM_LEDS, LED_STRIP_PIN, NEO_GRB + NEO_KHZ800);

// Score matrix
static Adafruit_NeoMatrix matrix(MATRIX_WIDTH, MATRIX_HEIGHT, LED_MATRIX_PIN,
  NEO_MATRIX_BOTTOM + NEO_MATRIX_RIGHT +
  NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG,
  NEO_GRB + NEO_KHZ800);

void displayInit() {
  strip.begin();
  strip.setBrightness(BRIGHTNESS_DEFAULT);
  strip.clear();
  strip.show();

  matrix.begin();
  matrix.setBrightness(BRIGHTNESS_DEFAULT);
  matrix.setTextWrap(false);
  matrix.clear();
  matrix.show();
}

void displaySetBrightness(uint8_t brightness) {
  strip.setBrightness(brightness);
  matrix.setBrightness(brightness);
}

void displayShowText(const String& text) {
  matrix.clear();

  // The built-in 5x7 font advances 6 pixels per character.
  int textWidth = text.length() * 6;
  int x = (matrix.width() - textWidth) / 2;
  if (x < 0) x = 0;

  matrix.setTextColor(matrix.Color(255, 255, 255));
  matrix.setCursor(x, 0);
  matrix.print(text);
  matrix.show();
}

void displayRenderScore(int greenCount, int redCount) {
  strip.clear();

  // Defensive clamp so the two bars can never overlap even if a caller passes
  // counts that sum to more than the strip length.
  if (greenCount < 0) greenCount = 0;
  if (redCount < 0) redCount = 0;
  if (greenCount > STRIP_NUM_LEDS) greenCount = STRIP_NUM_LEDS;
  if (greenCount + redCount > STRIP_NUM_LEDS) {
    redCount = STRIP_NUM_LEDS - greenCount;
  }

  for (int i = 0; i < greenCount; i++) {
    strip.setPixelColor(i, strip.Color(0, 255, 0));
  }
  for (int i = 0; i < redCount; i++) {
    strip.setPixelColor(STRIP_NUM_LEDS - 1 - i, strip.Color(255, 0, 0));
  }
  strip.show();

  displayShowText(String(greenCount) + ":" + String(redCount));
}

void displayOff() {
  strip.clear();
  strip.show();
  matrix.clear();
  matrix.show();
}

void displayAnimationSplit() {
  matrix.clear();
  for (int row = 0; row < MATRIX_HEIGHT / 2; row++) {
    for (int col = 0; col < matrix.width(); col++) {
      matrix.drawPixel(col, row, matrix.Color(255, 255, 255)); // top: white
    }
  }
  for (int row = MATRIX_HEIGHT / 2; row < MATRIX_HEIGHT; row++) {
    for (int col = 0; col < matrix.width(); col++) {
      matrix.drawPixel(col, row, matrix.Color(255, 0, 0));     // bottom: red
    }
  }
  matrix.show();
}
