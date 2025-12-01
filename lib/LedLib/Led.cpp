#include "Led.h"

void Led_Init() {
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(LED_GREEN_PIN, OUTPUT);
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_GREEN_PIN, LOW);
}

void Led_SetRed(bool on) {
    digitalWrite(LED_RED_PIN, on ? HIGH : LOW);
}

void Led_SetGreen(bool on) {
    digitalWrite(LED_GREEN_PIN, on ? HIGH : LOW);
}
