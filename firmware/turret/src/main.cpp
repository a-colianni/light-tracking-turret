#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "turret_servo.h"
#include "analog_joystick.h"
#include "lcd_display.h"

typedef enum{
    AUTO, MANUAL
} mode_types;

//global variables:
unsigned long prevSamplingTime = 0;
unsigned long prevLcdUpdateTime = 0;
mode_types mode = AUTO;
bool prevJoystickKeyState = false;


void setup() {
    Serial.begin(SERIAL_BAUD_RATE);

    initServo(); //initializing the servo motor
    initJoystick(); //initializing analog joystick
    initLcd(); //initializing lcd display
    lcdPrintMode("AUTO");
}

void loop() {
    static int error = 0; // keeps its value without being reset to 0 every loop

    unsigned long currTime = millis();

    if(currTime - prevSamplingTime >= READ_INTERVAL_MS){ //read every READ_INTERVAL_MS ms
        prevSamplingTime = currTime;

        LightReadings lightData = readPhotoresistors();

        error = getLightError(lightData);

        Serial.print("\nError: ");
        Serial.println(error);

        if(mode == AUTO)
            servoCompensateError(error);
        else{
            servoFollowJoystick(readXJoystick());
        }

        bool currJoystickKeyState = pressedKeyJoystick();
        if(currJoystickKeyState && !prevJoystickKeyState){ //this is true only at the instat the key is pressed (avoids multiple mode type changes when pressing the button a single time)
            mode = (mode == AUTO) ? MANUAL : AUTO;
            Serial.println((mode == AUTO) ? "Mode: AUTO" : "Mode: MANUAL");
            lcdPrintMode((mode == AUTO) ? "AUTO" : "MANUAL");
        }
        prevJoystickKeyState = currJoystickKeyState;
    }

    if(currTime - prevLcdUpdateTime >= LCD_DISPLAY_PRINT_INTERVAL_MS){
        prevLcdUpdateTime = currTime;
        if(mode == AUTO)
            lcdPrintError(error);
        else
            lcdPrintAngle(servoGetAngle());
    }

}
