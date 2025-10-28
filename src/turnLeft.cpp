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

  unsigned long targetPulses = calculatePulsesAngle(angle);

  float startYaw = getYawAngle();
  
  Serial.print("Поворот на: ");
  Serial.print(angle);
  Serial.print(" градусов, импульсов для прохождения: ");
  Serial.println(targetPulses);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  
  while (true) {
    float currentYaw = getYawAngle();
    float passedYaw = currentYaw - startYaw;
    if (passedYaw < 0) passedYaw += 360; // Если переполнили угол

    
    if(passedYaw >= angle || ((pulseCountRight + pulseCountLeft)/2) >= targetPulses){

      break;
    }
    delay(10);
  }

  // Стоп моторы
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  delay(500);
  Serial.println("Поворот завершён.");
}
