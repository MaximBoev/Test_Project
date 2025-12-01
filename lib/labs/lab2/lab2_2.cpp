#include "lab2_2.h"
#include <MySTDIO.h>


// ====== RTOS объекты ======
static SemaphoreHandle_t xButtonSemaphore = nullptr;
static QueueHandle_t     xDataQueue      = nullptr;

// ====== Состояния ======
static volatile uint8_t N = 0;
static volatile bool ledTask1State = LOW;

// ====== Прототипы задач ======
static void taskButton(void *pvParameters);
static void taskSync(void *pvParameters);
static void taskAsync(void *pvParameters);
static void taskReset(void *pvParameters);

// =================== Setup ===================
void Lab2_2_Setup()
{
  // STDIO
  STDIO_Init(); 

  // Пины
  pinMode(LAB22_BUTTON_PIN,       INPUT_PULLUP);
  pinMode(LAB22_BUTTON_RESET_PIN, INPUT_PULLUP);
  pinMode(LAB22_LED_TASK1_PIN,    OUTPUT);
  pinMode(LAB22_LED_TASK2_PIN,    OUTPUT);
  digitalWrite(LAB22_LED_TASK1_PIN, LOW);
  digitalWrite(LAB22_LED_TASK2_PIN, LOW);


  // RTOS объекты
  xButtonSemaphore = xSemaphoreCreateBinary();
  xDataQueue       = xQueueCreate(32, sizeof(uint8_t));

  if (xButtonSemaphore && xDataQueue)
  {
    xTaskCreate(taskButton, "Task1_Button", 128, NULL, 1, NULL);
    xTaskCreate(taskSync,   "Task2_Sync",   256, NULL, 1, NULL);
    xTaskCreate(taskAsync,  "Task3_Async",  256, NULL, 1, NULL);
    xTaskCreate(taskReset,  "Task4_Reset",  256, NULL, 1, NULL);
  }

  vTaskStartScheduler();
}

void Lab2_2_Loop()
{
  // пусто — всё делает FreeRTOS
}

// =================== Задачи ===================

// 1) Кнопка: краткая вспышка красного LED и сигнал семафора «пакет готов»
static void taskButton(void *pvParameters)
{
  TickType_t xLastWakeTime = xTaskGetTickCount();
  uint8_t prevState = HIGH;

  for (;;)
  {
    uint8_t cur = digitalRead(LAB22_BUTTON_PIN);
    if (cur == LOW && prevState == HIGH)
    {
      // Импульс на красный
      digitalWrite(LAB22_LED_TASK1_PIN, HIGH);
      ledTask1State = HIGH;
      vTaskDelay(LAB22_LED1_ON_MS);
      digitalWrite(LAB22_LED_TASK1_PIN, LOW);
      ledTask1State = LOW;

      // Сообщаем «синхронной» задаче
      xSemaphoreGive(xButtonSemaphore);
    }
    prevState = cur;
    vTaskDelayUntil(&xLastWakeTime, LAB22_BTN_PERIOD);
  }
}

// 2) Синхронная задача: ждёт семафор, увеличивает N,
// отправляет очередь 1..N и мигает зелёным N раз
static void taskSync(void *pvParameters)
{
  for (;;)
  {
    if (xSemaphoreTake(xButtonSemaphore, portMAX_DELAY) == pdTRUE)
    {
      if (N < 255) N++;

      // Отправляем в очередь последовательность 1..N с шагом
      for (uint8_t i = 1; i <= N; i++)
      {
        xQueueSendToBack(xDataQueue, &i, 0);
        vTaskDelay(LAB22_SYNC_STEP_MS);
      }
      // Маркер конца пакета
      uint8_t endMarker = 0;
      xQueueSendToBack(xDataQueue, &endMarker, 0);

      // Зелёный LED мигает N раз
      for (uint8_t i = 0; i < N; i++)
      {
        digitalWrite(LAB22_LED_TASK2_PIN, HIGH);
        vTaskDelay(LAB22_LED2_ON_MS);
        digitalWrite(LAB22_LED_TASK2_PIN, LOW);
        vTaskDelay(LAB22_LED2_OFF_MS);
      }
    }
  }
}

// 3) Асинхронная задача: читает очередь и печатает элементы, 0 = перевод строки
static void taskAsync(void *pvParameters)
{
  uint8_t val = 0;

  for (;;)
  {
    if (xQueueReceive(xDataQueue, &val, LAB22_Q_TIMEOUT_MS) == pdTRUE)
    {
      if (val == 0) {
        printf("\r\n");
      } else {
        printf("%u ", val);
      }
    }
    else
    {
      // Нет данных — чуть подождём
      vTaskDelay(LAB22_Q_TIMEOUT_MS);
    }
  }
}

// 4) Сброс N отдельной кнопкой
static void taskReset(void *pvParameters)
{
  for (;;)
  {
    if (digitalRead(LAB22_BUTTON_RESET_PIN) == LOW)
    {
      N = 0;
      vTaskDelay(pdMS_TO_TICKS(300)); // простая антидребезг/задержка
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
