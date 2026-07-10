#pragma once
#include <Arduino.h>

// HTTP access-point interface. webLoop() must be called from loop().

void webInit();
void webLoop();
