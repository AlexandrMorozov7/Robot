//moveForward.cpp
#include <Arduino.h>
#include <moveForward.h>
#include <encoderUtils.h>
#include <speedControl.h>
// Пины моторов
#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26

#define ENA 23
#define ENB 22



// Инициализация пинов и прерываний энкодера
void setupMoveForward() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  speedControlInit(100, 100, ENA, ENB);


  Serial.begin(115200);
}

// Расчёт, сколько импульсов нужно для заданного расстояния
 //

// Основная функция: проехать distance_m метров вперёд
void moveForwardDistance(float distance_m) {
  pulseCountLeft = 0;
  pulseCountRight = 0;

  unsigned long targetPulses = calculatePulsesDistance(distance_m);

  Serial.print("Заданное расстояние: ");
  Serial.print(distance_m);
  Serial.print(" м, импульсов для прохождения: ");
  Serial.println(targetPulses);

  // Оба мотора вперёд
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  while (((pulseCountLeft + pulseCountRight)/2) < targetPulses) {
    updateSpeeds();
    adjustSpeeds();

    Serial.print("Текущий счётчик импульсов: ");
    Serial.println("Левый "+ pulseCountLeft );
    Serial.println("Правый " + pulseCountRight);
    delay(500);
  }

  // Остановить моторы
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  setTargetPWM(0, 0);
  delay(5000);
  Serial.println("Движение завершено.");
}
