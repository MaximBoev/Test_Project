#include "DriverButton.h"

static const int MAX_BUTTONS = 10;
static int pins[MAX_BUTTONS];
static int countButtons = 0;

static uint8_t prevState[20];
static uint8_t currState[20];
static uint8_t stableState[20];
static unsigned long lastChange[20];

static bool inList(int pin) {
    for (int i=0; i<countButtons; i++)
        if (pins[i] == pin) return true;
    return false;
}

void buttonsInit()
{
    for (int i=0; i<20; i++) {
        prevState[i] = HIGH;
        currState[i] = HIGH;
        stableState[i] = HIGH;
        lastChange[i] = 0;
    }
}

void buttonAdd(int pin)
{
    if (countButtons < MAX_BUTTONS && !inList(pin)) {
        pins[countButtons++] = pin;
        pinMode(pin, INPUT_PULLUP);
    }
}

static bool debounceRead(int pin)
{
    int reading = digitalRead(pin);

    if (reading != stableState[pin])
        lastChange[pin] = millis();

    if (millis() - lastChange[pin] > 30)
        stableState[pin] = reading;

    return stableState[pin];
}

bool buttonIsPressed(int pin)
{
    prevState[pin] = currState[pin];
    currState[pin] = debounceRead(pin);

    return (prevState[pin] == HIGH && currState[pin] == LOW);
}

bool buttonRead(int pin)
{
    return debounceRead(pin);
}
