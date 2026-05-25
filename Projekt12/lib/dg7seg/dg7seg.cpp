
#include <Arduino.h>
#include "dg7seg.hpp"

const unsigned char digits[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

void displaysetup(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, char D1, char D2, char D3, char D4) {
  // pin setup
  pinMode(pinA, OUTPUT);
  pinMode(pinB, OUTPUT);
  pinMode(pinC, OUTPUT);
  pinMode(pinD, OUTPUT);
  pinMode(pinE, OUTPUT);
  pinMode(pinF, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(Dot,  OUTPUT);
  pinMode(D1,   OUTPUT);
  pinMode(D2,   OUTPUT);
  pinMode(D3,   OUTPUT);
  pinMode(D4,   OUTPUT);

  // startup animation - light each digit fully one by one
  for (int i = 0; i < 4; i++) {
    digitalWrite(D1, 0);
    digitalWrite(D2, 0);
    digitalWrite(D3, 0);
    digitalWrite(D4, 0);

    // all segments ON
    digitalWrite(pinA, 0);
    digitalWrite(pinB, 0);
    digitalWrite(pinC, 0);
    digitalWrite(pinD, 0);
    digitalWrite(pinE, 0);
    digitalWrite(pinF, 0);
    digitalWrite(pinG, 0);
    digitalWrite(Dot,  0);

    switch (i) {
      case 0: digitalWrite(D1, 1); break;
      case 1: digitalWrite(D2, 1); break;
      case 2: digitalWrite(D3, 1); break;
      case 3: digitalWrite(D4, 1); break;
    }
    delay(250);
  }

  // clean up - all off
  digitalWrite(D1, 0);
  digitalWrite(D2, 0);
  digitalWrite(D3, 0);
  digitalWrite(D4, 0);
  digitalWrite(pinA, 1);
  digitalWrite(pinB, 1);
  digitalWrite(pinC, 1);
  digitalWrite(pinD, 1);
  digitalWrite(pinE, 1);
  digitalWrite(pinF, 1);
  digitalWrite(pinG, 1);
  digitalWrite(Dot,  1);
}

void writedigit(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, unsigned char number) {
  digitalWrite(pinA, !((number >> 0) & 1));  // bit 0 = A
  digitalWrite(pinB, !((number >> 1) & 1));  // bit 1 = B
  digitalWrite(pinC, !((number >> 2) & 1));  // bit 2 = C
  digitalWrite(pinD, !((number >> 3) & 1));  // bit 3 = D
  digitalWrite(pinE, !((number >> 4) & 1));  // bit 4 = E
  digitalWrite(pinF, !((number >> 5) & 1));  // bit 5 = F
  digitalWrite(pinG, !((number >> 6) & 1));  // bit 6 = G
  digitalWrite(Dot,  !((number >> 7) & 1));  // bit 7 = DP
}

void position(char D1, char D2, char D3, char D4, char pos) {
  switch (pos) {
    case 1: digitalWrite(D1, 1); break;
    case 2: digitalWrite(D2, 1); break;
    case 3: digitalWrite(D3, 1); break;
    case 4: digitalWrite(D4, 1); break;
    default: break;
  }
}

void multiplexor(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, char D1, char D2, char D3, char D4, int cislo) {
  digitalWrite(D1, 0);
  digitalWrite(D2, 0);
  digitalWrite(D3, 0);
  digitalWrite(D4, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 1000) % 10]);
  digitalWrite(D1, 1);
  delayMicroseconds(2500);
  digitalWrite(D1, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 100) % 10]);
  digitalWrite(D2, 1);
  delayMicroseconds(2500);
  digitalWrite(D2, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 10) % 10]);
  digitalWrite(D3, 1);
  delayMicroseconds(2500);
  digitalWrite(D3, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 1) % 10]);
  digitalWrite(D4, 1);
  delayMicroseconds(2500);
  digitalWrite(D4, 0);
}