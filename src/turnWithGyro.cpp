#include <Arduino.h>
#include "turnWithGyro.h"
#include "encoderUtils.h"
#include "speedControl.h"
#include "mpuUtils.h"

#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26
#define ENA_PIN 25 // У тебя уже определён в moveForward.h
#define ENB_PIN 22 // У тебя уже определён в moveForward.h

// PID-коэффициенты (настроить под робота)
const float KP = 1.5; // Примерное значение
const float KI = 0.0;
const float KD = 0.1; // Примерное значение

const int MIN_PWM_TURN = 80;
const int MAX_PWM_TURN = 160;

void setupTurnWithGyro() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  // speedControlInit вызывается в setupMoveForward, повторно не нужно
  // speedControlInit(MIN_PWM_TURN, MIN_PWM_TURN, ENA_PIN, ENB_PIN);
}

void _executeTurn(float targetAngle, bool isLeft) {
  float currentAngle = readGyroAngle();
  float targetAbsolute = currentAngle + (isLeft ? targetAngle : -targetAngle);

  pulseCountLeft = 0;
  pulseCountRight = 0;

  float lastError = 0;
  float integral = 0;

  while (true) {
    float actualAngle = readGyroAngle();
    float error = targetAbsolute - actualAngle;

    // Нормализация угла
    while (error > 180.0) error -= 360.0;
    while (error < -180.0) error += 360.0;

    integral += error;
    float derivative = error - lastError;
    float correction = KP * error + KI * integral + KD * derivative;
    lastError = error;

    int leftSpeed = constrain((isLeft ? 1 : -1) * correction, MIN_PWM_TURN, MAX_PWM_TURN);
    int rightSpeed = constrain((isLeft ? -1 : 1) * correction, MIN_PWM_TURN, MAX_PWM_TURN);

    // Управление моторами
    if (isLeft) {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    }

    setTargetPWM(abs(leftSpeed), abs(rightSpeed));

    Serial.print("Gyro: ");
    Serial.print(actualAngle);
    Serial.print(", Target: ");
    Serial.print(targetAbsolute);
    Serial.print(", Error: ");
    Serial.println(error);

    if (abs(error) < 1.0) { // Допуск 1 градус
      break;
    }

    delay(20);
  }

  // Остановка
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  setTargetPWM(0, 0);
  Serial.print("Поворот ");
  Serial.print(isLeft ? "ВЛЕВО" : "ВПРАВО");
  Serial.println(" с гироскопом завершён.");
  delay(500);
}

void turnLeftGyro(float angle) {
  _executeTurn(angle, true);
}

void turnRightGyro(float angle) {
  _executeTurn(angle, false);
}