#include "score.h"
#include "config.h"
#include "display.h"

static int  greenCount = 0;
static int  redCount   = 0;
static int  brightness = BRIGHTNESS_DEFAULT;
static bool ledsOff    = false;

// Re-render the display, honouring the on/off state.
void scoreRefresh() {
  if (ledsOff) {
    displayOff();
  } else {
    displayRenderScore(greenCount, redCount);
  }
}

void scoreInit() {
  greenCount = 0;
  redCount   = 0;
  brightness = BRIGHTNESS_DEFAULT;
  ledsOff    = false;
  displaySetBrightness(brightness);
  scoreRefresh();
}

void scoreAddGreen() {
  if (greenCount + redCount >= STRIP_NUM_LEDS) return; // strip full
  greenCount++;
  ledsOff = false;
  scoreRefresh();
}

void scoreAddRed() {
  if (greenCount + redCount >= STRIP_NUM_LEDS) return; // strip full
  redCount++;
  ledsOff = false;
  scoreRefresh();
}

void scoreSubtractGreen() {
  if (greenCount <= 0) return;
  greenCount--;
  scoreRefresh();
}

void scoreSubtractRed() {
  if (redCount <= 0) return;
  redCount--;
  scoreRefresh();
}

void scoreReset() {
  greenCount = 0;
  redCount   = 0;
  ledsOff    = false;
  scoreRefresh();
}

void scoreIncreaseBrightness() {
  brightness += BRIGHTNESS_STEP;
  if (brightness > BRIGHTNESS_MAX) brightness = BRIGHTNESS_MAX;
  displaySetBrightness(brightness);
  scoreRefresh();
}

void scoreDecreaseBrightness() {
  brightness -= BRIGHTNESS_STEP;
  if (brightness < BRIGHTNESS_MIN) brightness = BRIGHTNESS_MIN;
  displaySetBrightness(brightness);
  scoreRefresh();
}

void scoreToggleLeds() {
  ledsOff = !ledsOff;
  scoreRefresh();
}

int  scoreGreen()      { return greenCount; }
int  scoreRed()        { return redCount; }
int  scoreBrightness() { return brightness; }
bool scoreLedsOff()    { return ledsOff; }
