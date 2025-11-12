#include <Arduino.h>
#include <turnRight.h>
#include <turnLeft.h>
#include <moveForward.h>
#include <encoderUtils.h>
#include <speedControl.h>
#include <mpuUtils.h>

void setup() {
  setupEncoders();


  setupMoveForward();


  setupTurnRight();
  
  setupTurnLeft();

  setupMPU();

  calibrateMotors();
  delay(1000);

Serial.begin(115200);

  

}

void loop() {


    turnLeft(120);
    delay(4000);


}
