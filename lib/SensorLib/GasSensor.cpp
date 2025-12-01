#include "GasSensor.h"

void GasSensor_Init() {
    pinMode(GAS_SENSOR_PIN, INPUT);
}

int GasSensor_ReadRaw() {
    return analogRead(GAS_SENSOR_PIN);
}

float GasSensor_ReadVoltage() {
    int raw = GasSensor_ReadRaw();
    return (raw * 5.0f) / 1023.0f;
}
