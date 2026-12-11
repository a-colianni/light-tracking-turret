#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "turret_servo.h"
#include "analog_joystick.h"

typedef enum{
    AUTO, MANUAL
} mode_types;

//global variables:
unsigned long prevSamplingTime = 0;
mode_types mode = AUTO;
bool prevJoystickKeyState = false;


void setup() {
    Serial.begin(SERIAL_BAUD_RATE);

    initServo(); //initializing the servo motor
    initJoystick(); //initializing analog joystick
}

void loop() {
    unsigned long currTime = millis();

    if(currTime - prevSamplingTime >= READ_INTERVAL_MS){ //read every READ_INTERVAL_MS ms
        prevSamplingTime = currTime;

        LightReadings lightData = readPhotoresistors();

        int error = getLightError(lightData);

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
        }
        prevJoystickKeyState = currJoystickKeyState;
    }

}
