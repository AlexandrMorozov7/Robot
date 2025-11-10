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

  

Serial.begin(115200);

  

}

void loop() {
    // bool calibrated = false;
    // if(!calibrated){
    //   calibrateMotors();delay(1000);
      
    //   calibrated = true;
    // }

   
    moveForwardDistance(0.5);

    turnLeft(120);

    moveForwardDistance(0.3);


    turnLeft(120);


    moveForwardDistance(0.5);

    turnRight(120);

    moveForwardDistance(0.3);

    turnRight(120);

}
