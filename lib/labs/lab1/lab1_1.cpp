#include <MySTDIO.h>
#include <Led.h>
#include "lab1_1.h"
#include <string.h>

void Lab1_1_Setup() {
    STDIO_Init();
    Led_Init();
    printf("System ready. Type 'led on' or 'led off'.\n");
}

void Lab1_1_Loop() {
    char buffer[32];
    if (fgets(buffer, sizeof(buffer), stdin) == nullptr) return;

    buffer[strcspn(buffer, "\r\n")] = '\0';

    if (strcmp(buffer, "led on") == 0) {
        Led_SetRed(true);
        printf("OK: LED is ON\n");
    } else if (strcmp(buffer, "led off") == 0) {
        Led_SetRed(false);
        printf("OK: LED is OFF\n");
    } else {
        printf("ERR: Unknown command\n");
    }
}
