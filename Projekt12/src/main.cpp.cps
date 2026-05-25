#include <Arduino.h>
#include "den2.hpp"
#include "dg7seg.hpp"

char pinA = 23;
char pinB = 18;
char pinC  = 32;
char pinD = 33;
char pinE = 25;
char pinF = 22;
char pinG = 14;
char D1 = 13;
char D2 = 21;
char D3 = 19;
char D4 = 5;
char Dot = 27;
char Button = 26;
char Buzzer = 15;
int cislo=0;
int sek=1;
int cps=1;
mytimerClass myTimer;
mytimerClass buttonTimer;

void setup() {
  displaysetup(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, D1, D2, D3, D4);

  
  //button
  pinMode(26, INPUT_PULLUP);
  pinMode(4, OUTPUT);
  digitalWrite(4, 0);
}
void loop() {
  if(myTimer.timepassed(1000) == 1){
    sek++;
  }


  if(buttonTimer.timepassed(20) == 1){
  bool current = digitalRead(26);
  static bool last = 1;
  
  if(current == 0 && last == 1){  // was HIGH, now LOW = just pressed
    cislo++;
  }
  last = current;
}
cps=cislo/sek;
  multiplexor(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, D1, D2, D3, D4,cps);
}