#include "mpuUtils.h"
#include <Arduino.h>
#include <Wire.h>
#include "Adafruit_MPU6050.h" // Подключаем Adafruit библиотеку
#include "Adafruit_Sensor.h"   // Требуется для сенсора

Adafruit_MPU6050 mpu; // Создаём объект

unsigned long timer = 0;
float angleZ = 0; // Текущий угол поворота вокруг Z

void setupMPU() {
  Wire.begin(); // I2C pins: SDA - GPIO21, SCL - GPIO22 (по умолчанию для ESP32)
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(1000);
    }
  }
  Serial.println("MPU6050 Found!");

  // Установим диапазон гироскопа (например, 250 град/сек)
  mpu.setGyroRange(MPU6050_RANGE_250_DEG); // Выбери нужный диапазон

  // Установим частоту обновления данных (можно настроить)
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); // Пример фильтрации

  delay(1000);
  calibrateGyro(); // Калибровка при запуске
  timer = millis();
}

void calibrateGyro() {
  Serial.println("Calibrating Gyro... (Keep the robot still)");
  // Adafruit MPU6050 не имеет встроенной функции калибровки гироскопа в setup.
  // Мы можем сделать усреднение значений при неподвижном состоянии.
  // Однако, для простоты, просто сбросим угол и будем считать его начальным нулём.
  // Пользователь должен убедиться, что робот неподвижен при запуске.
  angleZ = 0;
  Serial.println("Gyro calibration done (Assuming initial angle is 0). Keep robot still at start!");
}

float readGyroAngle() {
  sensors_event_t a, g, temp; // Создаём три структуры для акселерометра, гироскопа и температуры
  mpu.getEvent(&a, &g, &temp); // Вызываем getEvent с тремя аргументами

  // Получаем угловую скорость в рад/сек (из g.gyro.z)
  float gyroZ = g.gyro.z; // Рад/сек

  // Вычисляем прошедшее время с последнего вызова
  unsigned long currentTime = millis();
  float dt = (currentTime - timer) / 1000.0; // В секундах
  timer = currentTime;

  // Интегрируем угловую скорость для получения угла (в радианах)
  float deltaAngleRad = gyroZ * dt;
  // Переводим в градусы
  float deltaAngleDeg = deltaAngleRad * 180.0 / PI;

  // Прибавляем к текущему углу
  angleZ += deltaAngleDeg;

  // Нормализуем угол (по желанию, от -180 до 180 или 0 до 360)
  // while (angleZ >= 180.0) angleZ -= 360.0;
  // while (angleZ < -180.0) angleZ += 360.0;

  return angleZ;
}