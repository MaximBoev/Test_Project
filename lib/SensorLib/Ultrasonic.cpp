#include "Ultrasonic.h"

void Ultrasonic_Init() {
    pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
    pinMode(ULTRASONIC_ECHO_PIN, INPUT);
}

unsigned long Ultrasonic_ReadDuration() {
    digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
    return pulseIn(ULTRASONIC_ECHO_PIN, HIGH);
}

float Ultrasonic_ReadDistanceCM() {
    unsigned long duration = Ultrasonic_ReadDuration();
    return duration * 0.034f / 2.0f;
}
