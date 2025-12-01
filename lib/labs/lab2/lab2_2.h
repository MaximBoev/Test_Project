#pragma once

#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <queue.h>
#include <stdio.h>

// === ПИНЫ (локальные, без #define глобально) ===
static const uint8_t LAB22_BUTTON_PIN       = 9;   // кнопка запуска
static const uint8_t LAB22_BUTTON_RESET_PIN = 10;  // кнопка сброса N
static const uint8_t LAB22_LED_TASK1_PIN    = 3;   // красный
static const uint8_t LAB22_LED_TASK2_PIN    = 2;   // зелёный

// === Параметры времени ===
static const TickType_t LAB22_BTN_PERIOD   = pdMS_TO_TICKS(10);
static const TickType_t LAB22_LED1_ON_MS   = pdMS_TO_TICKS(1000);
static const TickType_t LAB22_SYNC_STEP_MS = pdMS_TO_TICKS(50);
static const TickType_t LAB22_LED2_ON_MS   = pdMS_TO_TICKS(300);
static const TickType_t LAB22_LED2_OFF_MS  = pdMS_TO_TICKS(500);
static const TickType_t LAB22_Q_TIMEOUT_MS = pdMS_TO_TICKS(200);

void Lab2_2_Setup();
void Lab2_2_Loop();
