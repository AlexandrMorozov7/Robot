//encoderUtils.cpp
#include "encoderUtils.h"
#include <Arduino.h>
const float WHEEL_DIAMETER = 0.04;
const float TRACK_WIDTH = 0.13;
const int SLOTS = 20;
volatile unsigned long pulseCountLeft = 0;
volatile unsigned long pulseCountRight = 0;
#define ENCODER_PIN_LEFT 4
#define ENCODER_PIN_RIGHT 34
void IRAM_ATTR encoderISR_Left() {
  pulseCountLeft++;
}

void IRAM_ATTR encoderISR_Right() {
  pulseCountRight++;
}

void setupEncoders() {
  pinMode(ENCODER_PIN_LEFT, INPUT);
  pinMode(ENCODER_PIN_RIGHT, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_LEFT), encoderISR_Left, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_RIGHT), encoderISR_Right, RISING);
  Serial.begin(115200);
}

unsigned long calculatePulsesDistance(float distance_m) {
  float wheelCircumference = PI * WHEEL_DIAMETER;
  float revolutions = distance_m / wheelCircumference;
  return revolutions * SLOTS;
}

unsigned long calculatePulsesAngle(float angle) {
  float robotCircumference = PI * TRACK_WIDTH;
  float arcLength = robotCircumference * (angle / 360.0);
  float revolutions = arcLength / (PI * WHEEL_DIAMETER);
  return revolutions * SLOTS * 1.5;
}