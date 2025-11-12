#include <speedControl.h>
#include <Arduino.h>
#include <encoderUtils.h> // для pulseCountLeft, pulseCountRight


#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26


// Пины PWM
 int ENA;
 int ENB;

int pwmLeft = 70;
int pwmRight = 70;
const int PWM_MIN = 90;
const int PWM_MAX = 90;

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
  static float filteredLeft = 0, filteredRight = 0;
  const float filterFactor = 0.3;
  
  unsigned long now = millis();
  if (now - lastTime >= 50) {
    float instantLeft = (pulseCountLeft - lastLeft) / ((now - lastTime) / 1000.0);
    float instantRight = (pulseCountRight - lastRight) / ((now - lastTime) / 1000.0);
    
    // Фильтр низких частот
    filteredLeft = filteredLeft * (1-filterFactor) + instantLeft * filterFactor;
    filteredRight = filteredRight * (1-filterFactor) + instantRight * filterFactor;
    
    speedLeft = filteredLeft;
    speedRight = filteredRight;
    
    lastLeft = pulseCountLeft;
    lastRight = pulseCountRight;
    lastTime = now;
  }
}

float speedCorrectionFactor = 1.0;

void calibrateMotors() {
  // Дать команду двигаться прямо 2 секунды
  setTargetPWM(100, 100);
  unsigned long startTime = millis();
  
  while (millis() - startTime < 2000) {
    updateSpeeds();
    delay(50);
  }
  
  // Вычислить коррекцию
  if (speedRight != 0) {
    speedCorrectionFactor = speedLeft / speedRight;
  }
  
  Serial.print("Correction factor: ");
  Serial.println(speedCorrectionFactor);
}
void adjustSpeeds() {
  static float prevError = 0;
  static float integral = 0;
  
  updateSpeeds(); // Обновляем скорости перед регулировкой
  
  // Целевая скорость - средняя от текущих скоростей
  float targetSpeed = (speedLeft + speedRight) / 2.0;
  
  // Ошибка - разность скоростей
  float error = speedLeft - speedRight;
  
  // Применяем калибровочный коэффициент
  error *= speedCorrectionFactor;
  
  // PID коэффициенты (требуют настройки)
  float Kp = 7;   // Пропорциональный
  float Ki = 0;   // Интегральный  
  float Kd = 1.3;   // Дифференциальный
  
  integral += error;
  integral = constrain(integral, -50, 50); // Антивиндовп
  
  float derivative = error - prevError;
  
  int correction = Kp * error + Ki * integral + Kd * derivative;
  correction = constrain(correction, -20, 20);
  
  // Применяем коррекцию
  int basePWM = 100; // Базовое значение PWM
  pwmLeft = basePWM - correction;
  pwmRight = basePWM + correction;
  
  pwmLeft = constrain(pwmLeft, PWM_MIN, PWM_MAX);
  pwmRight = constrain(pwmRight, PWM_MIN, PWM_MAX);
  
  prevError = error;
  
  analogWrite(ENA, pwmLeft);
  analogWrite(ENB, pwmRight);
  
  // Отладочная информация
  Serial.print("L:");
  Serial.print(speedLeft);
  Serial.print(" R:");
  Serial.print(speedRight);
  Serial.print(" PWM L:");
  Serial.print(pwmLeft);
  Serial.print(" PWM R:");
  Serial.println(pwmRight);
}
