#include "analog_joystick.h"
#include <Arduino.h>
#include "config.h"

void initJoystick(){
    pinMode(JOYSTICK_KEY_PIN, INPUT_PULLUP);
}

int readXJoystick(){
    return analogRead(JOYSTICK_X_PIN);
}

bool pressedKeyJoystick(){
    return (bool)(!digitalRead(JOYSTICK_KEY_PIN)); //key pin is in input pullup mode, so digitalRead returns 1 when the key is NOT pressed and 0 otherwise
}