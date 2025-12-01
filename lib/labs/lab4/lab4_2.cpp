#include "Relay.h"
#include "Motor.h"
#include "MLiquidCrystal.h"
#include "MySTDIO.h"

String command;

void Lab4_2_Setup() {
    STDIO_Init();
    Relay_Init();
    Motor_Init();
    LCD_Init();
    printf("System ready.\nCommands:\nON / OFF - Bulb\nMOTOR X - Speed (-100..100)\n");
}

void Lab4_2_Loop() {
    if (Serial.available() > 0) {
        command = Serial.readStringUntil('\n');
        command.trim();

        if (command.equalsIgnoreCase("ON")) {
            Relay_On();
            LCD_ShowBulb(true);
            printf("Bulb ON.\n");
        } 
        else if (command.equalsIgnoreCase("OFF")) {
            Relay_Off();
            LCD_ShowBulb(false);
            printf("Bulb OFF.\n");
        } 
        else if (command.startsWith("MOTOR ")) {
            int speed = command.substring(6).toInt();
            Motor_Control(speed);
            LCD_ShowMotor(speed);
            printf("Motor speed set to %d%%\n", speed);
        }
        else {
            printf("Unknown command: %s\nUse ON/OFF or MOTOR X\n", command.c_str());
        }
    }
}
