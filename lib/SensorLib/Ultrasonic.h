#pragma once
#include <Arduino.h>

#define ULTRASONIC_TRIG_PIN 12
#define ULTRASONIC_ECHO_PIN 11

void Ultrasonic_Init();
float Ultrasonic_ReadDistanceCM();
unsigned long Ultrasonic_ReadDuration();