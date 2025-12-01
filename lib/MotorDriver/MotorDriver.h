#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <Arduino.h>

void Motor_Init(int enablePin, int in1, int in2);
void Motor_SetPWM(int pwm);
void Motor_SetDirection(bool forward);
void Motor_Stop();

extern int MOTOR_ENABLE_PIN;
extern int MOTOR_IN1_PIN;
extern int MOTOR_IN2_PIN;

#endif
