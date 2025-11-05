#include "speedControl.h"
#include <Arduino.h>
#include "encoderUtils.h" // для pulseCountLeft, pulseCountRight

// Пины PWM
static int ENA, ENB;

int pwmLeft = 90;
int pwmRight = 90;
const int PWM_MIN = 80;
const int PWM_MAX = 120;

float speedLeft = 0;
float speedRight = 0;

unsigned long lastLeft = 0, lastRight = 0, lastTime = 0;

void speedControlInit(int pwmLeftInit, int pwmRightInit, int pinENA, int pinENB) {
  pwmLeft = pwmLeftInit;
  pwmRight = pwmRightInit;
  ENA = pinENA;
  ENB = pinENB;
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  analogWrite(ENA, pwmLeft);
  analogWrite(ENB, pwmRight);
  lastLeft = pulseCountLeft;
  lastRight = pulseCountRight;
  lastTime = millis();
}

void setTargetPWM(int left, int right) {
  pwmLeft = constrain(left, PWM_MIN, PWM_MAX);
  pwmRight = constrain(right, PWM_MIN, PWM_MAX);
  analogWrite(ENA, pwmLeft);
  analogWrite(ENB, pwmRight);
}

void updateSpeeds() {
  unsigned long now = millis();
  if (now - lastTime >= 50) {
    speedLeft = (pulseCountLeft - lastLeft) / ((now - lastTime) / 1000.0); // имп./сек
    speedRight = (pulseCountRight - lastRight) / ((now - lastTime) / 1000.0);
    lastLeft = pulseCountLeft;
    lastRight = pulseCountRight;
    lastTime = now;
  }
}

void adjustSpeeds() {
  // float error = speedLeft - speedRight;
  // int correction = error * 7; // коэффициент P-регулирования
  // pwmLeft -= correction;
  // pwmRight += correction;
  // pwmLeft = constrain(pwmLeft, PWM_MIN, PWM_MAX);
  // pwmRight = constrain(pwmRight, PWM_MIN, PWM_MAX);
  // analogWrite(ENA, pwmLeft);
  // analogWrite(ENB, pwmRight);
  float error = speedLeft - speedRight;
  static float prevError = 0;
  static float integral = 0;

  float Kp = 6;
  float Ki = 0.3;
  float Kd = 2;

  integral += error;
  integral = constrain(integral, -100, 100); // полезно ограничить интеграл

  float derivative = error - prevError;

  int correction = Kp * error + Ki * integral + Kd * derivative;
  correction = constrain(correction, -30, 30); // не слишком резко

  pwmLeft -= correction;
  pwmRight += correction;

  pwmLeft = constrain(pwmLeft, PWM_MIN, PWM_MAX);
  pwmRight = constrain(pwmRight, PWM_MIN, PWM_MAX);

  prevError = error;

  analogWrite(ENA, pwmLeft);
  analogWrite(ENB, pwmRight);

}
