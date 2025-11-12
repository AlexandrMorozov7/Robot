#include <Arduino.h>

#include <turnLeft.h>
#include <moveForward.h>
#include <encoderUtils.h>
#include <speedControl.h>
#include <mpuUtils.h>

void setup() {
  setupEncoders();


  setupMoveForward();

  
  setupTurnLeft();

  setupMPU();

  calibrateMotors();
  delay(1000);

Serial.begin(115200);

  

}

void loop() {

    moveForwardDistance(0.6);
    turnLeft(60);
    moveForwardDistance(0.3);
    turnLeft(60);
    moveForwardDistance(0.6);
    turnRight(60);
    moveForwardDistance(0.3);
    turnRight(60);
}
