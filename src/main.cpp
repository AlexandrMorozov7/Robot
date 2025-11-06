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

  
calibrateMotors();
delay(1000);
Serial.begin(115200);

  

}

void loop() {
    // bool calibrated = false;
    // if(!calibrated){
    //   calibrateMotors();delay(1000);
      
    //   calibrated = true;
    // }

   
    // moveForwardDistance(0.5);

    // turnLeft(90);

    turnRight(360);
    delay(500);
//  moveForwardDistance(2);


//  turnLeft(90);


//  moveForwardDistance(4);

//  turnRight(90);

//  moveForwardDistance(2);

//  turnRight(90);

}
