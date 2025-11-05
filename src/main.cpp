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



  
  calibrateMotors();delay(1000);
}

void loop() {
    


 moveForwardDistance(1);

//  turnLeft(90);

//  moveForwardDistance(2);


//  turnLeft(90);


//  moveForwardDistance(4);

//  turnRight(90);

//  moveForwardDistance(2);

//  turnRight(90);

}
