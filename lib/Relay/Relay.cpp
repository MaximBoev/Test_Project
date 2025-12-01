// Relay.cpp
#include "Relay.h"

static bool rState = false;

void Relay_Init() {
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, RELAY_OFF_STATE);
}

void Relay_On() {
    rState = true;
    digitalWrite(RELAY_PIN, RELAY_ON_STATE);
}

void Relay_Off() {
    rState = false;
    digitalWrite(RELAY_PIN, RELAY_OFF_STATE);
}

bool RelayState() {
    return rState;
}