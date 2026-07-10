#include "ir.h"
#include "config.h"
#include "score.h"
#include "display.h"

#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

static IRrecv irrecv(IR_RECEIVE_PIN);
static decode_results results;

static unsigned long lastIrTime = 0;
static const unsigned long DEBOUNCE_MS = 100;

// NEC codes emitted by the bundled remote. Comparing raw integers avoids the
// heap churn of building a HEX String for every frame.
enum : uint32_t {
  IR_1     = 0xFFA25D,
  IR_8     = 0xFFA857,
  IR_0     = 0xFF9867,
  IR_STAR  = 0xFF6897,
  IR_HASH  = 0xFFB04F,
  IR_UP    = 0xFF18E7,
  IR_DOWN  = 0xFF4AB5,
  IR_LEFT  = 0xFF10EF,
  IR_RIGHT = 0xFF5AA5,
  IR_OK    = 0xFF38C7,
};

void irInit() {
  irrecv.enableIRIn();
}

static void handleCode(uint32_t code) {
  switch (code) {
    case IR_STAR:  scoreAddGreen();          break;
    case IR_HASH:  scoreAddRed();            break;
    case IR_0:     scoreReset();             break;
    case IR_LEFT:  scoreSubtractGreen();     break;
    case IR_RIGHT: scoreSubtractRed();       break;
    case IR_UP:    scoreIncreaseBrightness();break;
    case IR_DOWN:  scoreDecreaseBrightness();break;
    case IR_OK:    scoreRefresh();           break;
    case IR_1:     displayAnimationSplit();  break;
    case IR_8:     scoreToggleLeds();        break;
    default:       /* unmapped code / NEC repeat: ignore */ break;
  }
}

void irLoop() {
  if (!irrecv.decode(&results)) return;

  // NEC repeat frames arrive as 0xFFFFFFFF while a button is held; ignore them.
  uint32_t code = (uint32_t)results.value;
  if (code != 0xFFFFFFFF && (millis() - lastIrTime) > DEBOUNCE_MS) {
    lastIrTime = millis();
    Serial.print(F("Received IR code: 0x"));
    Serial.println(code, HEX);
    handleCode(code);
  }

  irrecv.resume();
}
