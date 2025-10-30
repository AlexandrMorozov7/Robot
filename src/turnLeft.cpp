// turnRight.cpp
#include <Arduino.h>
#include <turnLeft.h>
#include <encoderUtils.h>
// Задаём распиновку L298N
#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26

// Пин подключения оптопары H2010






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
  unsigned long targetPulses = calculatePulsesAngle(angle);

  Serial.print("Поворот на: ");
  Serial.print(angle);
  Serial.print(" градусов, импульсов для прохождения: ");
  Serial.println(targetPulses);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Крутим до достижения нужного количества импульсов
  while (((pulseCountLeft + pulseCountRight)/2)  < targetPulses) {
    Serial.print("Текущий счётчик импульсов: ");
    Serial.println("Левый " + pulseCountLeft);
    Serial.println("Правый " + pulseCountRight);
    delay(10);
  }

  // Стоп моторы
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  delay(3000);
  Serial.println("Поворот завершён.");
}
