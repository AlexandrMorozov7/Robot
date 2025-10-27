#include <Arduino.h>
#include <turnRight.h>
#include <turnLeft.h>
#include <moveForward.h>
#include <encoderUtils.h>

void setup() {
  setupEncoder();


  setupMoveForward();


  setupTurnRight();
  
  setupTurnLeft();
}

void loop() {

}
