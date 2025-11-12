// turnRight.cpp
#include <Arduino.h>
#include <turnLeft.h>
#include <encoderUtils.h>
#include <mpuUtils.h>


#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26



// Инициализация пинов моторов и энкодера (вызвать в setup)
void setupTurnLeft() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);




  Serial.begin(115200);
}


// Главная функция поворота (вызвать в main.cpp: turnRight(angle);)
void turnLeft(float angle) {
  pulseCountLeft = 0;  
  pulseCountRight = 0;

  float startYaw = getYawAngle();
  float targetYaw = startYaw + angle;

  Serial.print("Поворот на: ");
  Serial.print(angle);
  Serial.print(" градусов. Начальный Yaw: ");
  Serial.print(startYaw);
  Serial.print(", целевой Yaw: ");
  Serial.println(targetYaw);

  // Установка направления вращения (левое колесо назад, правое вперёд)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  while (true) {
    float currentYaw = getYawAngle();

    // Вычисляем пройденный угол с учётом переполнения 360 -> 0
    float passedYaw;
    if (currentYaw >= startYaw) {
      passedYaw = currentYaw - startYaw;
    } else {
      // Переполнение через 0
      passedYaw = (360.0 - startYaw) + currentYaw;
    }

    Serial.print("Current Yaw: ");
    Serial.print(currentYaw);
    Serial.print(", Passed: ");
    Serial.print(passedYaw);
    Serial.print(", Target: ");
    Serial.println(angle);

    if (passedYaw <= angle - 60) {
      break;
    }
    delay(10);
  }

  // Остановка моторов
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  delay(500);
  Serial.println("Поворот завершён.");

  delay(4000);
}
