
#include <mpuUtils.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;
unsigned long timer = 0;
float yaw = 0;

void setupMPU() {
  Wire.begin(18, 21); // SDA, SCL для ESP32S
  if (!mpu.begin()) {
    Serial.println("MPU6050 connection failed!");
    while (1) delay(10);
  }
  Serial.println("MPU6050 ready!");
  
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  
  // Калибровка - считываем начальное смещение
  delay(100);
  sensors_event_t a, g, temp;
  float gyroZ_bias = 0;
  for(int i = 0; i < 100; i++) {
    mpu.getEvent(&a, &g, &temp);
    gyroZ_bias += g.gyro.z;
    delay(10);
  }
  gyroZ_bias /= 100.0;
  
  yaw = 0;
  timer = millis();
}

float getYawAngle() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  unsigned long now = millis();
  float dt = (now - timer) / 1000.0; // В секундах
  
  if (dt > 0.1) dt = 0.1; // Ограничиваем максимальный интервал
  
  // g.gyro.z — в радианах/сек, преобразуем в градусы/сек
  float gZ_dps = g.gyro.z * 180.0 / PI;
  
  // Убираем небольшой дрейф
  if (fabs(gZ_dps) < 0.5) gZ_dps = 0;
  
  yaw += gZ_dps * dt;
  timer = now;

  // Нормализуем угол от 0 до 360
  if (yaw >= 360) yaw -= 360;
  if (yaw < 0) yaw += 360;
  
  return yaw;
}

void resetYaw() {
  yaw = 0;
}