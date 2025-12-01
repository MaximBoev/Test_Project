#pragma once
#include <Arduino.h>

#define MOTOR_ENABLE_PIN 11
#define MOTOR_PIN1 10
#define MOTOR_PIN2 9

void Motor_Init();
void Motor_Control(int speed);