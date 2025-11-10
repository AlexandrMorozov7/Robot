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
  
  // Калибруем моторы перед движением
  calibrateMotors();
  
  unsigned long targetPulses = calculatePulsesDistance(distance_m);
  
  Serial.print("Target pulses: ");
  Serial.println(targetPulses);
  
  // Устанавливаем начальные PWM значения
  setTargetPWM(100, 100);
  
  // Оба мотора вперёд
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  
  unsigned long lastPrint = 0;
  unsigned long avgPulses = 0;
  
  do {
    updateSpeeds();
    adjustSpeeds();
    
    // Используем среднее значение импульсов
    avgPulses = (pulseCountLeft + pulseCountRight) / 2;
    
    // Редкий вывод для отладки
    if (millis() - lastPrint > 200) {
      Serial.print("Avg pulses: ");
      Serial.println(avgPulses);
      lastPrint = millis();
    }
    
    delay(10); // Небольшая задержка для стабильности
    
  } while (avgPulses < targetPulses);
  
  // Плавная остановка
  for (int i = max(pwmLeft, pwmRight); i >= 0; i -= 5) {
    setTargetPWM(i, i);
    delay(50);
  }
  
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  
  Serial.println("Movement completed.");

  delay(3000);
}
