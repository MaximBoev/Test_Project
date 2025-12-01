#include "lab6_1.h"

unsigned long lastTick = 0;
unsigned long lastBlink = 0;

byte currentState = OFF;

void Lab6_1_Setup()
{
    STDIO_Init(9600);

    buttonsInit();
    buttonAdd(BUTTON1_PIN);
    buttonAdd(BUTTON2_PIN);

    ledSetup(RED_LED_PIN);
    ledOff(RED_LED_PIN);

    Serial.println("System Ready");
    printFSMState(currentState);
}

void stateBlink()
{
    if (millis() - lastBlink >= BLINK_PERIOD) {
        changeLedState(RED_LED_PIN, !digitalRead(RED_LED_PIN));
        lastBlink = millis();
    }
}

void Lab6_1_Loop()
{
    if (millis() - lastTick >= SYSTEM_TICK)
    {
        bool b1_pressed = buttonIsPressed(BUTTON1_PIN);
        bool b2_pressed = buttonIsPressed(BUTTON2_PIN);

        bool b1 = buttonRead(BUTTON1_PIN);
        bool b2 = buttonRead(BUTTON2_PIN);

        if (b1_pressed) {
            printf("Button1 pressed\n");
            if (checkTransition(currentState, b1, b2)) {
                currentState = fsmGetNextState(currentState);
                printFSMState(currentState);
            }
        }

        if (b2_pressed) {
            printf("Button2 pressed\n");
            if (checkTransition(currentState, b1, b2)) {
                currentState = fsmGetNextState(currentState);
                printFSMState(currentState);
            }
        }

        switch (currentState)
        {
            case OFF:   ledOff(RED_LED_PIN); break;
            case ON:    ledOn(RED_LED_PIN); break;
            case BLINK: stateBlink(); break;
        }

        lastTick = millis();
    }
}
