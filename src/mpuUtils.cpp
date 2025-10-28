#include "mpuUtils.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;
unsigned long timer = 0;
float yaw = 0;

void setupMPU() {
  Wire.begin();
  if (!mpu.begin()) {
    Serial.println("MPU6050 connection failed!");
    while (1) delay(10);
  }
  Serial.println("MPU6050 ready!");
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  yaw = 0;
  timer = millis();
}

// Получаем изменение угла с гироскопа GZ и суммируем
float getYawAngle() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  unsigned long now = millis();
  float dt = (now - timer) / 1000.0; // В секундах
  timer = now;

  // g.gyro.z — в радианах/сек
  float gZ_dps = g.gyro.z * 180.0 / PI;   // В градусах/сек
  yaw += gZ_dps * dt;

  // Нормализуем угол
  if (yaw > 360) yaw -= 360;
  if (yaw < -360) yaw += 360;
  return yaw;
}
