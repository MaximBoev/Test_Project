#include "MLiquidCrystal.h"

static LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

void LCD_Init() {
    lcd.begin(16, 2);
}

void LCD_Clear() {
    lcd.clear();
}

void LCD_Print(const char* text) {
    lcd.print(text);
}

void LCD_PrintAt(uint8_t col, uint8_t row, const char* text) {
    lcd.setCursor(col, row);
    lcd.print(text);
}

void LCD_ShowStatus(const char* status) {
    lcd.clear();
    lcd.print("Relay: ");
    lcd.print(status);
}

void LCD_ShowBulb(bool on) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(on ? "Bulb is ON" : "Bulb is OFF");
}

void LCD_ShowMotor(int speed) {
    lcd.setCursor(0, 1);
    if (speed == 0) {
        lcd.print("Motor is OFF     ");
    } else {
        lcd.print("Motor Speed: ");
        lcd.print(speed);
        lcd.print("   "); // очистка хвоста
    }
}