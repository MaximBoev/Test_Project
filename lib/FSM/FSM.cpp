#include "FSM.h"

struct Row {
    byte cur;
    byte btn1;
    byte btn2;
    byte next;
};

Row table[] = {
    {OFF,   LOW,  HIGH, ON},
    {ON,    HIGH, LOW,  BLINK},
    {BLINK, LOW,  HIGH, OFF}
};

byte fsmGetNextState(byte curState)
{
    for (int i=0; i<3; i++)
        if (table[i].cur == curState)
            return table[i].next;

    return OFF;
}

bool checkTransition(byte curState, byte b1, byte b2)
{
    for (int i=0; i<3; i++) {
        if (table[i].cur == curState &&
            table[i].btn1 == b1 &&
            table[i].btn2 == b2)
            return true;
    }
    return false;
}

void printFSMState(byte state)
{
    switch(state)
    {
        case OFF:   printf("STATE: OFF\n"); break;
        case ON:    printf("STATE: ON\n"); break;
        case BLINK: printf("STATE: BLINK\n"); break;
    }
}
