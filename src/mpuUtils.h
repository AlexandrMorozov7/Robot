#pragma once

void setupMPU();
float readGyroAngle(); // Возвращает текущий угол поворота (Z-axis)
void calibrateGyro(); // Функция калибровки гироскопа