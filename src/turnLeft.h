// turnRight.h
#pragma once
void setupTurnLeft();
void turnLeft(float angle);
void turnRight(float angle);
extern const int TURN_SPEED;


void preciseTurnLeft(float angle);
void fineTuneTurn(float targetAngle, float tolerance = 1.0);


extern const int SLOW_TURN_SPEED;