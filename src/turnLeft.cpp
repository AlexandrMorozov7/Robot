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





  Serial.begin(115200);
}

void _executeTurn(float targetAngle, bool isLeft) {
  pulseCountLeft = 0;
  pulseCountRight = 0;

  float startYaw = getYawAngle();

  Serial.print("Поворот на: ");
  Serial.print(targetAngle);
  Serial.print(" градусов. Начальный Yaw: ");
  Serial.println(startYaw);

  // Установка направления (левое колесо назад, правое вперёд) — поворот налево
  if(isLeft){
  digitalWrite(IN1, HIGH);    
  digitalWrite(IN2, LOW);   
  digitalWrite(IN3, HIGH);   
  digitalWrite(IN4, LOW);    
  }else if(!isLeft){
      digitalWrite(IN1, LOW);    
  digitalWrite(IN2, HIGH);   
  digitalWrite(IN3, LOW);   
  digitalWrite(IN4, HIGH);    
  }
  // Плавный разгон до TURN_SPEED
  for (int pwm = 30; pwm <= TURN_SPEED; pwm += ACCEL_STEP) {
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
    Serial.println(targetAngle);

    if (isLeft) {
      // Для левого поворота: дельта должна быть положительной
      if (delta >= targetAngle - MIN_TURN_ANGLE) {
        break;
      }
    } else {
      // Для правого поворота: дельта должна быть отрицательной
      if (delta <= -targetAngle + MIN_TURN_ANGLE) {
        break;
      }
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


  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);


  Serial.println("Поворот завершён.");



  delay(3000);
}

void turnLeft(float angle) {
  _executeTurn(angle, true);
}

void turnRight(float angle) {
  _executeTurn(angle, false);
}