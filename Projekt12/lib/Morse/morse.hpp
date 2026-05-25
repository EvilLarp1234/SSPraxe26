#ifndef MORSE_HPP
#define MORSE_HPP

#include <Arduino.h>
#include "den2.hpp"

extern const uint8_t SEG[7];
extern const char*   MORSE_TABLE[26];
extern const uint8_t SEG_CHARS[26];

const uint8_t SEG_DASH = 0x40;
const uint8_t SEG_OFF  = 0x00;

// Call this first with your pin numbers, then call morseSetup()
void morseConfig(char buttonPin, char d1, char d2, char d3, char d4,
                 int dotThresholdMs, int letterGapMs);
void morseSetup();
void morseTick();

#endif // MORSE_HPP
