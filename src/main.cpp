#include <Arduino.h>
#include <turnRight.h>
#include <turnLeft.h>
#include <moveForward.h>
#include <encoderUtils.h>
#include <mpuUtils.h>


void setup() {
  setupEncoders();


  setupMoveForward();


  setupTurnRight();
  
  setupTurnLeft();

  setupMPU();
}

void loop() {

    
    

 moveForwardDistance(4);

 turnLeft(90);

 moveForwardDistance(2);


 turnLeft(90);


 moveForwardDistance(4);

 turnRight(90);

 moveForwardDistance(2);

 turnRight(90);

}
