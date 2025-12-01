#include "lab5_1.h"
#include "Relay.h"
#include "TemperatureSensor.h"
#include "MLiquidCrystal.h"
#include "MySTDIO.h"

static float setPoint = 25.0;
static float hysteresis = 2.0;
static float currentTemp = 0.0;

static String command;

// ---------------------- SETUP ----------------------
void Lab5_1_Setup() {
    STDIO_Init();
    LCD_Init();
    Relay_Init();
    tempSensorInit(A0);

    LCD_Clear();
    LCD_Print("System Ready");
    delay(800);
    LCD_Clear();

    printf("System initialized.\n");
    printf("Commands:\n");
    printf("SET <value>\n");
    printf("HYS <value>\n");
}

// ---------------------- HEATER CONTROL ----------------------
static void controlHeater() {
    if (currentTemp < setPoint - hysteresis / 2) {
        Relay_On();
    } 
    else if (currentTemp > setPoint + hysteresis / 2) {
        Relay_Off();
    }
}

// ---------------------- LCD UPDATE ----------------------
static void updateLCD() {
    LCD_Clear();

    char line1[16];
    snprintf(line1, 16, "Temp:%.1fC", currentTemp);
    LCD_PrintAt(0, 0, line1);

    char line2[16];
    snprintf(line2, 16, "Set:%.1fC %s",
             setPoint,
             RelayState() ? "ON" : "OFF");

    LCD_PrintAt(0, 1, line2);
}

// ---------------------- COMMAND PARSER ----------------------
static void processCommands() {
    if (!Serial.available()) return;

    command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();

    if (command.startsWith("SET")) {
        setPoint = command.substring(3).toFloat();
        printf("SetPoint = %.1f\n", setPoint);
    }
    else if (command.startsWith("HYS")) {
        hysteresis = command.substring(3).toFloat();
        printf("Hysteresis = %.1f\n", hysteresis);
    }
    else {
        printf("Unknown command\n");
    }
}

// ---------------------- MAIN LOOP ----------------------
void Lab5_1_Loop() {
    currentTemp = tempSensorRead();

    controlHeater();
    updateLCD();
    processCommands();

    printf("%.2f,%.2f\n", currentTemp, setPoint); // Arduino Plotter

    delay(500);
}
