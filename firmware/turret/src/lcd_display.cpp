#include "lcd_display.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd_display(LCD_EXPANSION_CHIP_ADDRESS, LCD_N_COLUMNS, LCD_N_ROWS);

void initLcd(){
    lcd_display.init();
    lcd_display.backlight();

    lcd_display.setCursor(0,0);
    lcd_display.print("                "); //prints 16 spaces to clean the line
    lcd_display.setCursor(0,0);
    lcd_display.print("Mode: ");

    // what to print on the second line depends on the mode: AUTO -> error, MANUAL -> angle, so this line is not initialized
    lcd_display.setCursor(0, 1); //second line
    lcd_display.print("                ");
}

void lcdPrintMode(const char* mode){
    char buf[17]; //16 characters + '\0'
    snprintf(buf, sizeof(buf), "Mode: %-10s", mode);

    lcd_display.setCursor(0,0); //second line
    lcd_display.print(buf);
}

void lcdPrintError(int error){
    char buf[17]; //16 characters + '\0'
    snprintf(buf, sizeof(buf), "Error: %-9d", error);

    lcd_display.setCursor(0,1); //second line
    lcd_display.print(buf);
}

void lcdPrintAngle(int angle){
    char buf[17]; //16 characters + '\0'
    snprintf(buf, sizeof(buf), "Angle: %-9d", angle);

    lcd_display.setCursor(0,1); //second line
    lcd_display.print(buf);
}