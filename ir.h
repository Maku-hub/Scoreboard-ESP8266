#pragma once
#include <Arduino.h>

// VS1838B IR receiver. irLoop() must be called continuously from loop().

void irInit();
void irLoop();
