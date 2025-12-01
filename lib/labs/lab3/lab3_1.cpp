#include <MySTDIO.h>
#include <Led.h>
#include <Ultrasonic.h>
#include <GasSensor.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include "lab3_1.h"

#define BUTTON_PIN 13

// глобальные переменные как в первом куске
int gasSensorAnalogValue = 0;
int gasSensorVoltage = 0;
unsigned long ultrasonicSensorDuration = 0;
int ultrasonicSensorDistance = 0;

byte prevButtonState = HIGH;
byte currentButtonState = HIGH;
byte runningMode = 0;

SemaphoreHandle_t xButtonSemaphore;
QueueHandle_t xDataQueue;

void changeRunningMode();
void taskButton(void *pvParameters);
void taskUltrasonicSensor(void *pvParameters);
void taskGasSensor(void *pvParameters);
void taskReport(void *pvParameters);

void Lab3_1_Setup() {
    STDIO_Init();
    Led_Init();
    Ultrasonic_Init();
    GasSensor_Init();

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    xButtonSemaphore = xSemaphoreCreateBinary();
    xDataQueue = xQueueCreate(32, sizeof(byte));

    if (xButtonSemaphore != NULL && xDataQueue != NULL) {
        xTaskCreate(taskButton, "TaskButton", 128, NULL, 1, NULL);
        xTaskCreate(taskUltrasonicSensor, "TaskUltrasonic", 256, NULL, 1, NULL);
        xTaskCreate(taskGasSensor, "TaskGas", 256, NULL, 1, NULL);
        xTaskCreate(taskReport, "TaskReport", 256, NULL, 1, NULL);
    }

    vTaskStartScheduler();
}

void Lab3_1_Loop() {}

void taskButton(void *pvParameters) {
    const TickType_t xFrequency = pdMS_TO_TICKS(50);
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        prevButtonState = currentButtonState;
        currentButtonState = digitalRead(BUTTON_PIN);
        if (currentButtonState == LOW && currentButtonState != prevButtonState) {
            changeRunningMode();
            xSemaphoreGive(xButtonSemaphore);
            vTaskDelay(pdMS_TO_TICKS(200));
        }
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void taskUltrasonicSensor(void *pvParameters) {
    const TickType_t xFrequency = pdMS_TO_TICKS(1000);
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        if (runningMode == 1 || runningMode == 3) {
            ultrasonicSensorDuration = Ultrasonic_ReadDuration();
            ultrasonicSensorDistance = (int)Ultrasonic_ReadDistanceCM();
        }
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void taskGasSensor(void *pvParameters) {
    const TickType_t xFrequency = pdMS_TO_TICKS(500);
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        if (runningMode == 2 || runningMode == 3) {
            gasSensorAnalogValue = GasSensor_ReadRaw();
            gasSensorVoltage = (int)(GasSensor_ReadVoltage() * 1000);
        }
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void taskReport(void *pvParameters) {
    const TickType_t xFrequency = pdMS_TO_TICKS(500);
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        printf("=======================\r\n");
        printf("Report:\r\n");
        printf("Gas sensor analog value: %d \r\n", gasSensorAnalogValue);
        printf("Gas sensor voltage: %d mV\r\n", gasSensorVoltage);
        printf("Duration: %lu mks\r\n", ultrasonicSensorDuration);
        printf("Distance: %d cm\r\n", ultrasonicSensorDistance);
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void changeRunningMode() {
    runningMode++;
    if (runningMode >= 4) runningMode = 0;
    switch (runningMode) {
        case 0:
            Led_SetRed(false);
            Led_SetGreen(false);
            gasSensorAnalogValue = 0;
            gasSensorVoltage = 0;
            ultrasonicSensorDuration = 0;
            ultrasonicSensorDistance = 0;
            break;
        case 1:
            Led_SetRed(true);
            Led_SetGreen(false);
            gasSensorAnalogValue = 0;
            gasSensorVoltage = 0;
            break;
        case 2:
            Led_SetRed(false);
            Led_SetGreen(true);
            ultrasonicSensorDuration = 0;
            ultrasonicSensorDistance = 0;
            break;
        case 3:
            Led_SetRed(true);
            Led_SetGreen(true);
            break;
    }
}
