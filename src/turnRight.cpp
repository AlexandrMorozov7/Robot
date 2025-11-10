// turnRight.cpp
#include <Arduino.h>
#include <turnRight.h>
#include <encoderUtils.h>
// Задаём распиновку L298N
#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26

// Пин подключения оптопары H2010


// Физические параметры — если изменятся, только здесь
const float WHEEL_DIAMETER = 0.07; // диаметр колеса (метры)
const float TRACK_WIDTH = 0.13;     // база между колесами (метры)
const int SLOTS = 20;               // количество прорезей/импульсов на 1 оборот




// Инициализация пинов моторов и энкодера (вызвать в setup)
void setupTurnRight() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);




  Serial.begin(115200);
}


// Главная функция поворота (вызвать в main.cpp: turnRight(angle);)
void turnRight(float angle) {
  pulseCountRight = 0;  // сбросить счётчик
  pulseCountLeft = 0;
  unsigned long targetPulses = calculatePulsesAngle(angle);

  Serial.print("Поворот на: ");
  Serial.print(angle);
  Serial.print(" градусов, импульсов для прохождения: ");
  Serial.println(targetPulses);

  // Запуск: левое колесо вперед, правое назад (разворот на месте)
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  // Крутим до достижения нужного количества импульсов
  while (((pulseCountRight + pulseCountLeft)) < targetPulses) {
    Serial.print("Текущий счётчик импульсов: ");
    Serial.println("Левый "+ pulseCountLeft);
    Serial.println("Правый " + pulseCountRight);
    delay(10);
  }

  // Стоп моторы
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  delay(500);
  Serial.println("Поворот завершён.");

  delay(1500);
}
