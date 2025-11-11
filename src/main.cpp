#include <Arduino.h>
#include <turnWithGyro.h>
#include <moveForward.h>
#include <encoderUtils.h>
#include <speedControl.h>

void setup() {
  setupEncoders();


  setupMoveForward();



  calibrateMotors();
  delay(1558);
  Serial.begin(115200);

}

void loop() {

    
    

 moveForwardDistance(2);


  turnLeftGyro(90); // Используем гироскоп

  moveForwardDistance(0.6);

  turnLeftGyro(90);

  moveForwardDistance(2);

  turnRightGyro(90);

  moveForwardDistance(0.6);

  turnRightGyro(60);

}
