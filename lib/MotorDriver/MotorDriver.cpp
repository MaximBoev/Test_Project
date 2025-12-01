#include "MotorDriver.h"

int MOTOR_ENABLE_PIN = 0;
int MOTOR_IN1_PIN = 0;
int MOTOR_IN2_PIN = 0;

void Motor_Init(int enablePin, int in1, int in2) {
    MOTOR_ENABLE_PIN = enablePin;
    MOTOR_IN1_PIN = in1;
    MOTOR_IN2_PIN = in2;

    pinMode(MOTOR_ENABLE_PIN, OUTPUT);
    pinMode(MOTOR_IN1_PIN, OUTPUT);
    pinMode(MOTOR_IN2_PIN, OUTPUT);

    Motor_Stop();
}

void Motor_SetPWM(int pwm) {
    analogWrite(MOTOR_ENABLE_PIN, pwm);
}

void Motor_SetDirection(bool forward) {
    digitalWrite(MOTOR_IN1_PIN, forward ? HIGH : LOW);
    digitalWrite(MOTOR_IN2_PIN, forward ? LOW : HIGH);
}

void Motor_Stop() {
    analogWrite(MOTOR_ENABLE_PIN, LOW);
}
