#include <Arduino.h>
#include <turnRight.h>
#include <turnLeft.h>
#include <moveForward.h>
#include <encoderUtils.h>

void setup() {
  setupEncoders();


  setupMoveForward();


  setupTurnRight();
  
  setupTurnLeft();
}

void loop() {

    
    

 moveForwardDistance(2);

//  turnLeft(90);

//  moveForwardDistance(0.6);


//  turnLeft(90);


//  moveForwardDistance(2);

//  turnRight(90);

//  moveForwardDistance(0.6);

 //turnRight(60);

}
