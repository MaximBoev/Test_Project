#include <MySTDIO.h>
#include <Led.h>
#include <Ultrasonic.h>
#include <GasSensor.h>
#include <Filters.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include "lab3_2.h"

#define BUTTON_PIN 13
#define INJECT_TEST_NOISE 1

// -------------------- переменные ---------------------
int gasSensorAnalogValue = 0;
int gasSensorVoltage = 0;

unsigned long ultrasonicSensorDuration = 0;
int ultrasonicSensorDistance = 0;

FilterBuffer gasBuffer;
FilterBuffer distanceBuffer;

float gasSaltPepper = 0;
float gasWeighted = 0;
float distSaltPepper = 0;
float distWeighted = 0;

byte prevButtonState = HIGH;
byte currentButtonState = HIGH;
byte runningMode = 0;

SemaphoreHandle_t xButtonSemaphore;
QueueHandle_t xDataQueue;

// -------------------- задачи ---------------------
void changeRunningMode();
void taskButton(void *pvParameters);
void taskUltrasonicSensor(void *pvParameters);
void taskGasSensor(void *pvParameters);
void taskReport(void *pvParameters);

// -------------------- вспомогательное ---------------------
void printFloat(const char* label, float value, const char* suffix) {
    char buf[24];
    dtostrf(value, 0, 2, buf);
    printf("%s%s%s\r\n", label, buf, suffix);
}

void Lab3_2_Setup() {
    STDIO_Init();
    Led_Init();
    Ultrasonic_Init();
    GasSensor_Init();
    Filter_Init(gasBuffer);
    Filter_Init(distanceBuffer);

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

void Lab3_2_Loop() {}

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
            float distance = Ultrasonic_ReadDistanceCM();

#if INJECT_TEST_NOISE
            float jitter = random(-20, 21) / 10.0;
            if (random(0, 10) == 0) jitter += 15.0;
            distance += jitter;
#endif

            ultrasonicSensorDistance = (int)distance;
            Filter_AddSample(distanceBuffer, distance);
            distSaltPepper = Filter_SaltAndPepper(distanceBuffer);
            distWeighted = Filter_Weighted(distanceBuffer);
        }
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

void taskGasSensor(void *pvParameters) {
    const TickType_t xFrequency = pdMS_TO_TICKS(500);
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        if (runningMode == 2 || runningMode == 3) {
            float value = GasSensor_ReadRaw();

#if INJECT_TEST_NOISE
            float jitter = random(-30, 31);
            if (random(0, 10) == 0) jitter += 200;
            value += jitter;
            if (value < 0) value = 0;
            if (value > 1023) value = 1023;
#endif

            gasSensorAnalogValue = (int)value;
            gasSensorVoltage = (int)((value * 5.0 / 1023.0) * 1000);

            Filter_AddSample(gasBuffer, value);
            gasSaltPepper = Filter_SaltAndPepper(gasBuffer);
            gasWeighted = Filter_Weighted(gasBuffer);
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

        printf("[GAS SENSOR]\r\n");
        printf("Raw: %d ", gasSensorAnalogValue);
        printFloat("Voltage: ", gasSensorVoltage / 1000.0, " V");
        printFloat("Salt & Pepper: ", gasSaltPepper, "");
        printFloat("Weighted Avg : ", gasWeighted, "");

        printf("[ULTRASONIC SENSOR]\r\n");
        printf("Duration: %lu mks\r\n", ultrasonicSensorDuration);
        printf("Distance raw: %d cm\r\n", ultrasonicSensorDistance);
        printFloat("Salt & Pepper: ", distSaltPepper, " cm");
        printFloat("Weighted Avg : ", distWeighted, " cm");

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
            gasSaltPepper = gasWeighted = 0;
            distSaltPepper = distWeighted = 0;
            Filter_Init(gasBuffer);
            Filter_Init(distanceBuffer);
            break;
        case 1:
            Led_SetRed(true);
            Led_SetGreen(false);
            Filter_Init(gasBuffer);
            gasSensorAnalogValue = 0;
            gasSensorVoltage = 0;
            break;
        case 2:
            Led_SetRed(false);
            Led_SetGreen(true);
            Filter_Init(distanceBuffer);
            ultrasonicSensorDuration = 0;
            ultrasonicSensorDistance = 0;
            break;
        case 3:
            Led_SetRed(true);
            Led_SetGreen(true);
            break;
    }
}
