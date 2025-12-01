#pragma once
#include <Arduino.h>
#include <stdio.h>

void STDIO_Init(unsigned long baud = 9600);
bool stdioHasData();
String stdioGetString();
