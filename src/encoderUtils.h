//encoderUtils.h
#pragma once
extern volatile unsigned long pulseCountLeft;
extern volatile unsigned long pulseCountRight;
void encoderISR_Left();
void encoderISR_Right();
void setupEncoders();

unsigned long calculatePulsesDistance(float distance_m);
unsigned long calculatePulsesAngle(float angle);