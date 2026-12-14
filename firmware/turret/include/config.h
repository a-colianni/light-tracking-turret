#pragma once

#include <Arduino.h>

// pin numbers
#define PHOTORESISTOR_LEFT A0
#define PHOTORESISTOR_RIGHT A1
#define SERVO_CONTROL_PIN 9
#define JOYSTICK_X_PIN A5
#define JOYSTICK_KEY_PIN 2

#define SERIAL_BAUD_RATE 9600
#define READ_INTERVAL_MS 30

#define SERVO_MIN_ANGLE 15
#define SERVO_MAX_ANGLE 165
#define SERVO_CENTER_ANGLE 90

#define LIGHT_ERROR_GUARDBAND 15

#define JOYSTICK_DEADBAND 30

#define KP 0.02 // Proportional gain. It is the term that multiplies the light error in order to map it into an angle degree error
#define KD 0.01 //Derivative gain
#define KI 0.001 //Integral gain
#define MAX_INTEGRAL 100.0