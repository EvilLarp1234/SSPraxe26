#include <Arduino.h>
#include "den2.hpp"
 
bool mytimerClass::timepassed(int timetowait){
  if (toch == 0) {
    toch = millis() + timetowait;
  }
  if (millis() < toch) {
    return false;
  } else {
    toch = 0;
    return true;
  }
}
 
bool timepassed_ptr(unsigned long *toch, int timetowait){
  if (*toch == 0) {
    *toch = millis() + timetowait;
  }
  if (millis() < *toch) {
    return 0;
  } else {
    *toch = 0;
    return 1;
  }
}
 
void blik1(int pin){
  static mytimerClass timer;
  if(timer.timepassed(500)){
    digitalWrite(pin, !digitalRead(pin));
  }
}
 
bool timepassed_withStruct(Mytimer& timer, int timetowait){
  if (timer.toch == 0) {
    timer.toch = millis() + timetowait;
  }
  if (millis() < timer.toch) {
    return 0;
  } else {
    timer.toch = 0;
    return 1;
  }
}