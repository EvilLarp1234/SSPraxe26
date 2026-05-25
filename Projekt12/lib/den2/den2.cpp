#include <Arduino.h>
#include "den2.hpp"
 
bool mytimerClass::timepassed(int timetowait){
  /** @brief Checks if the specified time has passed
   * @param timetowait The time to wait (in milliseconds)
   * @return true if the time has passed, false otherwise
   */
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
  /** @brief Checks if the specified time has passed
   * @param toch Pointer to the timer variable to use
   * @param timetowait The time to wait (in milliseconds)
   * @return true if the time has passed, false otherwise
   */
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
  /** @brief Toggles the state of a pin at regular intervals
   * @param pin The pin to toggle
   */
  static mytimerClass timer;
  if(timer.timepassed(500)){
    digitalWrite(pin, !digitalRead(pin));
  }
}
 
bool timepassed_withStruct(Mytimer& timer, int timetowait){
  /** @brief Checks if the specified time has passed
   * @param timer The timer object to use
   * @param timetowait The time to wait (in milliseconds)
   * @return true if the time has passed, false otherwise
   */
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