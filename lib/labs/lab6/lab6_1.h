#ifndef LAB6_1_H
#define LAB6_1_H

#include <Arduino.h>
#include "MySTDIO.h"
#include "DriverButton.h"
#include "DriverLed.h"
#include "FSM.h"

#define RED_LED_PIN 8
#define BUTTON1_PIN 9
#define BUTTON2_PIN 10

#define SYSTEM_TICK 10
#define BLINK_PERIOD 300

void Lab6_1_Setup();
void Lab6_1_Loop();

#endif
