#include "Motor.h"
#include <Arduino.h>

void Motor_Init() {
    pinMode(MOTOR_ENABLE_PIN, OUTPUT);
    pinMode(MOTOR_PIN1, OUTPUT);
    pinMode(MOTOR_PIN2, OUTPUT);
    digitalWrite(MOTOR_ENABLE_PIN, LOW);
}

void Motor_Control(int speed) {
    if (speed == 0) {
        digitalWrite(MOTOR_ENABLE_PIN, LOW);
    } else {
        int dir = (speed > 0) ? HIGH : LOW;
        digitalWrite(MOTOR_PIN1, !dir);
        digitalWrite(MOTOR_PIN2, dir);

        int pwmValue = map(abs(speed), 0, 100, 0, 255);
        analogWrite(MOTOR_ENABLE_PIN, pwmValue);
    }
}
