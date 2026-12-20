#pragma once
#include <stdint.h>
enum { LOW, HIGH, OUTPUT, INPUT_PULLDOWN };
void digitalWrite(uint8_t pin, uint8_t value);
int digitalRead(uint8_t pin);
inline void pinMode(uint8_t, int) {}
inline void delayMicroseconds(int) {}
