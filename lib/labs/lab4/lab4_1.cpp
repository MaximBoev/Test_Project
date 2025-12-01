#include "Relay.h"
#include "MLiquidCrystal.h"
#include "MySTDIO.h"   
#include "lab4_1.h"

String command;

void Lab4_1_Setup() {
    STDIO_Init();
    LCD_Init();
    Relay_Init();
    printf("System initialized.\nType ON or OFF to control relay.\n");
}

void Lab4_1_Loop() {
    if (Serial.available()) {
        command = Serial.readStringUntil('\n');
        command.trim();
        command.toUpperCase();

        if (command == "ON") {
            Relay_On();
            LCD_ShowStatus("ON");
            printf("Relay turned ON.\n");
        } 
        else if (command == "OFF") {
            Relay_Off();
            LCD_ShowStatus("OFF");
            printf("Relay turned OFF.\n");
        } 
        else {
            printf("Unknown command: %s\nUse ON or OFF.\n", command.c_str());
        }
    }
}
