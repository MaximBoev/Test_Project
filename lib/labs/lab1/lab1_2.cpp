#include <MySTDIO.h>
#include <MLiquidCrystal.h>
#include <MKeypad.h>
#include <Led.h>
#include "lab1_2.h"
#include <string.h>
#include <ctype.h>

static const char correctCode[] = "1234";
static char inputCode[5];
static int codeIndex = 0;

void Lab1_2_Setup() {
    STDIO_Init();
    LCD_Init();
    Keypad_Init();
    Led_Init();
    LCD_Print("Enter Code:");
}

void Lab1_2_Loop() {
    char key = Keypad_GetKey();
    if (!key) return;

    printf("[KEYPAD] Pressed key: %c\n", key);

    if (isdigit(key) && codeIndex < 4) {
        inputCode[codeIndex++] = key;
        LCD_PrintAt(codeIndex - 1, 1, "*");
    }

    if (key == '#') {
        inputCode[codeIndex] = '\0';
        LCD_PrintAt(0, 1, "                "); // очистить вторую строку
        if (strcmp(inputCode, correctCode) == 0) {
            LCD_PrintAt(0, 1, "Access Granted");
            Led_SetGreen(true);
            Led_SetRed(false);
        } else {
            LCD_PrintAt(0, 1, "Access Denied ");
            Led_SetGreen(false);
            Led_SetRed(true);
        }
        codeIndex = 0;
        delay(2000);
        LCD_Clear();
        LCD_Print("Enter Code:");
    }

    if (key == '*') {
        codeIndex = 0;
        LCD_PrintAt(0, 1, "                ");
        printf("[SYSTEM] Code cleared\n");
    }
}
