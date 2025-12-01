#ifndef DRIVER_BUTTON_H
#define DRIVER_BUTTON_H

#include <Arduino.h>

void buttonsInit();
void buttonAdd(int pin);
bool buttonIsPressed(int pin);
bool buttonRead(int pin);

#endif
