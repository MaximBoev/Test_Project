#include <Arduino.h>
#include <MySTDIO.h>
#include <Led.h>
#include "lab2_1.h"

// ----------------------------- Константы -----------------------------
#define SYSTEM_TICK_MS 1
#define TIME_SEC 1000

#define BUTTON_LED_PIN   9
#define BUTTON_INC_PIN   10
#define BUTTON_DEC_PIN   11

//#define LED_RED_PIN   3
//#define LED_GREEN_PIN 2

#define TASK_1_OFFSET       (TIME_SEC * 1) / SYSTEM_TICK_MS
#define TASK_1_RECCURENCY   (TIME_SEC / 20) / SYSTEM_TICK_MS

#define TASK_2_OFFSET       (TIME_SEC * 2) / SYSTEM_TICK_MS
int task2Reccurency = (TIME_SEC / 2) / SYSTEM_TICK_MS;
#define ADDITIONAL_RECCURENCY 100

#define TASK_3_OFFSET       (TIME_SEC * 2) / SYSTEM_TICK_MS
#define TASK_3_RECCURENCY   (TIME_SEC / 20) / SYSTEM_TICK_MS

// ----------------------------- Глобальные переменные -----------------------------
int task1Counter = TASK_1_OFFSET;
int task2Counter = TASK_2_OFFSET;
int task3Counter = TASK_3_OFFSET;

byte redLedState = LOW;
unsigned long lastTick = 0;
bool systemHasChanges = true;

byte prevButtonState = HIGH;
byte currentButtonState = HIGH;

// ----------------------------- Прототипы -----------------------------
void Task_LedPushButton();
void Task_LedBlink();
void Task_IncDecPushButton();
void Task_Idle();

// ----------------------------- Setup -----------------------------
void Lab2_1_Setup() {
    STDIO_Init();
    Led_Init();

    pinMode(BUTTON_LED_PIN, INPUT_PULLUP);
    pinMode(BUTTON_INC_PIN, INPUT_PULLUP);
    pinMode(BUTTON_DEC_PIN, INPUT_PULLUP);

    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(LED_GREEN_PIN, OUTPUT);

    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_GREEN_PIN, LOW);
}

// ----------------------------- Loop -----------------------------
void Lab2_1_Loop() {
    if (millis() - lastTick >= SYSTEM_TICK_MS) {

        if (--task1Counter <= 0) {
            Task_LedPushButton();
            task1Counter = TASK_1_RECCURENCY;
        }

        if (--task2Counter <= 0) {
            Task_LedBlink();
            task2Counter = task2Reccurency;
        }

        if (--task3Counter <= 0) {
            Task_IncDecPushButton();
            task3Counter = TASK_3_RECCURENCY;
        }

        Task_Idle();

        lastTick = millis();
    }
}

// ----------------------------- Task 1 -----------------------------
void Task_LedPushButton() {
    prevButtonState = currentButtonState;
    currentButtonState = digitalRead(BUTTON_LED_PIN);

    if (currentButtonState == LOW && currentButtonState != prevButtonState) {
        redLedState = !redLedState;
        digitalWrite(LED_RED_PIN, redLedState);
        systemHasChanges = true;
    }
}

// ----------------------------- Task 2 -----------------------------
void Task_LedBlink() {
    if (redLedState == LOW) {
        digitalWrite(LED_GREEN_PIN, !digitalRead(LED_GREEN_PIN));
    } else {
        digitalWrite(LED_GREEN_PIN, LOW);
    }
}

// ----------------------------- Task 3 -----------------------------
void Task_IncDecPushButton() {
    if (redLedState == LOW) {
        if (digitalRead(BUTTON_INC_PIN) == LOW) {
            task2Reccurency += ADDITIONAL_RECCURENCY;
            if (task2Reccurency > 10000) task2Reccurency = 10000;
            systemHasChanges = true;
        }
        if (digitalRead(BUTTON_DEC_PIN) == LOW) {
            task2Reccurency -= ADDITIONAL_RECCURENCY;
            if (task2Reccurency < 50) task2Reccurency = 50;
            systemHasChanges = true;
        }
    }
}

// ----------------------------- Task Idle -----------------------------
void Task_Idle() {
    if (systemHasChanges) {
        const char* ledStatus = (redLedState == LOW) ? "OFF" : "ON";
        printf("=================================\r\n");
        printf("Red LED: %s | Green LED freq: %d ms\r\n", ledStatus, task2Reccurency);

        if (digitalRead(BUTTON_INC_PIN) == LOW)    printf("Button INC pressed\r\n");
        if (digitalRead(BUTTON_DEC_PIN) == LOW)    printf("Button DEC pressed\r\n");
        if (digitalRead(BUTTON_LED_PIN) == LOW)    printf("Button TASK1 pressed\r\n");

        systemHasChanges = false;
    }
}
