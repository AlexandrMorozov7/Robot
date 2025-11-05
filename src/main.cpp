#include <Arduino.h>
#include <turnRight.h>
#include <turnLeft.h>
#include <moveForward.h>
#include <encoderUtils.h>
#include <speedControl.h>

void setup() {
  setupEncoders();


  setupMoveForward();


  setupTurnRight();
  
  setupTurnLeft();
}

void loop() {

    adjustSpeeds();
    updateSpeeds();
    

 moveForwardDistance(1);

//  turnLeft(90);

//  moveForwardDistance(2);


//  turnLeft(90);


//  moveForwardDistance(4);

//  turnRight(90);

//  moveForwardDistance(2);

//  turnRight(90);

}
