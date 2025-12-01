#include "TemperatureSensor.h"
#include <Arduino.h>

static int tempPin;

void tempSensorInit(int pin) {
    tempPin = pin;
}

float tempSensorRead() {
    int raw = analogRead(tempPin);
    float voltage = raw * (5.0 / 1023.0);
    return (voltage - 0.5) * 100.0; // TMP36 формула
}
