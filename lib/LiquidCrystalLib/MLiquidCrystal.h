#pragma once
#include <Arduino.h>
#include <LiquidCrystal.h>

#define LCD_RS 13
#define LCD_EN 12
#define LCD_D4 7
#define LCD_D5 6
#define LCD_D6 5
#define LCD_D7 4

void LCD_Init();
void LCD_Clear();
void LCD_Print(const char* text);
void LCD_PrintAt(uint8_t col, uint8_t row, const char* text);
void LCD_ShowStatus(const char* status);
void LCD_ShowBulb(bool on);
void LCD_ShowMotor(int speed);
