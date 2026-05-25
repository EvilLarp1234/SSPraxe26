#include <Arduino.h>
#include "den1.hpp"

void nonblockingsemafor(char R, char Y, char G){
  enum SemaphoreState{
    STOP,
    GET_READY,
    GO,
    ATTENTION
  }; 
    static SemaphoreState state = STOP;
    switch (state)
    {
    case STOP:{
    digitalWrite(G, 0);
    digitalWrite(Y, 0);
    digitalWrite(R, 1);
    delay(5000);
    if(timepassed(5000)){
        state=GET_READY;
    }
    break;
    }
    case GET_READY:{
    digitalWrite(G, 0);
    digitalWrite(Y, 1);
    digitalWrite(R, 1);
    delay(2000);
    if(timepassed(2000)){
        state=GO;
    }
    break;
    }
    case GO:{
    digitalWrite(G, 1);
    digitalWrite(Y, 0);
    digitalWrite(R, 0);
    if(timepassed(5000)){
        state=ATTENTION;
    }
    break;
    }
    case ATTENTION:{
    digitalWrite(G, 0);
    digitalWrite(Y, 1);
    digitalWrite(R, 0);
    if(timepassed(5000)){
        state=STOP;
    }
    break;
    }
    default:
    break;
    }
}

bool timepassed(int timetowait){
  static unsigned long timeofchange=0;
  if (timeofchange==0) {
    timeofchange=millis()+timetowait;
  }
  if (millis()<timeofchange) {
    return 0;
  }
  else {
    timeofchange=0;
    return 1;
  }
}
