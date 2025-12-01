#pragma once
#include <Arduino.h>

#define GAS_SENSOR_PIN A0

void GasSensor_Init();
int  GasSensor_ReadRaw();
float GasSensor_ReadVoltage();
