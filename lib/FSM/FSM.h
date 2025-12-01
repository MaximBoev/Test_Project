#ifndef FSM_H
#define FSM_H

#include <Arduino.h>

#define OFF   0
#define ON    1
#define BLINK 2

byte fsmGetNextState(byte curState);
bool checkTransition(byte curState, byte btn1, byte btn2);
void printFSMState(byte state);

#endif
