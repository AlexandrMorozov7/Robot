#pragma once

void speedControlInit(int pwmLeftInit, int pwmRightInit, int pinENA, int pinENB);
void updateSpeeds();
void adjustSpeeds();
void setTargetPWM(int left, int right);
void calibrateMotors();


extern int ENA;
extern int ENB;


extern float speedCorrectionFactor;

extern int pwmLeft;
extern int pwmRight;
extern float speedLeft;
extern float speedRight;
