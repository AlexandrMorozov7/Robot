// turnLeft.cpp
#include <Arduino.h>
#include <turnLeft.h>
#include <encoderUtils.h>
#include <mpuUtils.h>

#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26

// Пины PWM
#define ENA_PIN 25
#define ENB_PIN 2

const int TURN_SPEED = 80;        // Медленная скорость для поворота
const int ACCEL_STEP = 5;         // Шаг изменения скорости
const int ACCEL_DELAY_MS = 30;    // Задержка между шагами разгона
const int MIN_TURN_ANGLE = 1.0;   // Минимальный угол, чтобы не зациклиться

// Вспомогательная функция разности углов с учётом переполнения
float getDeltaYaw(float start, float current) {
  float diff = current - start;
  if (diff > 180) diff -= 360;
  else if (diff < -180) diff += 360;
  return diff;
}

void setupTurnLeft() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA_PIN, OUTPUT);
  pinMode(ENB_PIN, OUTPUT);



  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA_PIN, 0);
  analogWrite(ENB_PIN, 0);


  Serial.begin(115200);
}

void turnLeft(float angle) {
  pulseCountLeft = 0;
  pulseCountRight = 0;

  float startYaw = getYawAngle();

  Serial.print("Поворот на: ");
  Serial.print(angle);
  Serial.print(" градусов. Начальный Yaw: ");
  Serial.println(startYaw);

  // Установка направления (левое колесо назад, правое вперёд) — поворот налево
  digitalWrite(IN1, HIGH);    
  digitalWrite(IN2, LOW);   
  digitalWrite(IN3, HIGH);   
  digitalWrite(IN4, LOW);    

  // Плавный разгон до TURN_SPEED
  for (int pwm = 0; pwm <= TURN_SPEED; pwm += ACCEL_STEP) {
    analogWrite(ENA_PIN, pwm);  // Используем правильные пины
    analogWrite(ENB_PIN, pwm);
    delay(ACCEL_DELAY_MS);
  }

  // Поворот с постоянной скоростью
  while (true) {
    float currentYaw = getYawAngle();
    float delta = getDeltaYaw(startYaw, currentYaw);

    Serial.print("Delta Yaw: ");
    Serial.print(delta);
    Serial.print(" / Target: ");
    Serial.println(angle);

    if (delta >= angle - MIN_TURN_ANGLE) {
      break;
    }
    delay(10);
  }

  // Плавное торможение до 0
  for (int pwm = TURN_SPEED; pwm >= 0; pwm -= ACCEL_STEP) {
    analogWrite(ENA_PIN, pwm);
    analogWrite(ENB_PIN, pwm);
    delay(ACCEL_DELAY_MS);
  }

  // Полная остановка
  analogWrite(ENA_PIN, 0);
  analogWrite(ENB_PIN, 0);
  delay(200);

  Serial.println("Поворот завершён.");

  delay(3000);
}