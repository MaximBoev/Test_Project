#pragma once
#include <Arduino.h>

#define LED_RED_PIN   3  // можно вынести в config.h
#define LED_GREEN_PIN 2

void Led_Init();
void Led_SetRed(bool on);
void Led_SetGreen(bool on);
