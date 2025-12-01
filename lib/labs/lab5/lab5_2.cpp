#include "lab5_2.h"
#include "MotorDriver.h"
#include "PIDController.h"
#include "MLiquidCrystal.h"
#include "MySTDIO.h"
#include <Arduino.h>

float MAX_RPM = 350;
float realRPM = 0;
int requestedSpeed = 0;

// ====== ВИРТУАЛЬНЫЙ RPM ДЛЯ TINKERCAD ======
static float simulateRPM(int pwm) {
    return realRPM * 0.85 + map(pwm, 0, 255, 0, MAX_RPM) * 0.15;
}

// ====== ОБРАБОТКА КОМАНД ЧЕРЕЗ MySTDIO ======
static void processCommands5_2() {
    if (!stdioHasData()) return;

    String cmd = stdioGetString();
    cmd.trim();

    if (cmd.startsWith("speed ")) {
        int sp = cmd.substring(6).toInt();
        if (sp < 0) sp = 0;
        if (sp > 100) sp = 100;
        requestedSpeed = sp;

        LCD_PrintAt(0, 1, "Set:");
        LCD_Print(String(requestedSpeed).c_str());
        LCD_Print("%   ");
    }
    else if (cmd.startsWith("kp ")) {
        kp = cmd.substring(3).toFloat();
        printf("kp updated: %.2f\n", kp);
    }
    else if (cmd.startsWith("ti ")) {
        ti = cmd.substring(3).toFloat();
        printf("ti updated: %.2f\n", ti);
    }
    else if (cmd.startsWith("td ")) {
        td = cmd.substring(3).toFloat();
        printf("td updated: %.2f\n", td);
    }
    else {
        printf("Unknown command.\n");
        printf("Use: speed <0..100>, kp <v>, ti <v>, td <v>\n");
    }
}

// ====================== SETUP ==========================
void Lab5_2_Setup() {
    STDIO_Init(9600);

    LCD_Init();
    LCD_Clear();
    LCD_Print("System Ready");

    Motor_Init(10, 9, 8);    // enable, in1, in2
    Motor_SetDirection(true);

    printf("PID System Initialized.\n");
    printf("Commands:\n");
    printf("speed <0..100>\nkp <value>\nti <value>\ntd <value>\n");

    delay(1000);
    LCD_Clear();
}

// ====================== LOOP ===========================
void Lab5_2_Loop() {

    processCommands5_2();

    float setpointRPM = (requestedSpeed / 100.0) * MAX_RPM;

    int pwm = PID_Compute(setpointRPM, realRPM);
    Motor_SetPWM(pwm);

    realRPM = simulateRPM(pwm);

    LCD_PrintAt(0, 0, "RPM:");
    LCD_Print(String((int)realRPM).c_str());
    LCD_Print("   ");

    delay(T);
}
