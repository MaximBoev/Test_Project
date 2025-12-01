// Relay.h
#pragma once
#include <Arduino.h>

#define RELAY_PIN 8
#define RELAY_ON_STATE HIGH
#define RELAY_OFF_STATE LOW

void Relay_Init();
void Relay_On();
void Relay_Off();
bool RelayState();