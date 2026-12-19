#pragma once

#include <Arduino.h>

// pin numbers:
#define PHOTORESISTOR_LEFT A0
#define PHOTORESISTOR_RIGHT A1
#define SERVO_CONTROL_PIN 9
#define JOYSTICK_X_PIN A2
#define JOYSTICK_KEY_PIN 2

#define SERIAL_BAUD_RATE 9600
#define READ_INTERVAL_MS 30

// servo:
#define SERVO_MIN_ANGLE 15
#define SERVO_MAX_ANGLE 165
#define SERVO_CENTER_ANGLE 90

#define LIGHT_ERROR_GUARDBAND 15

// joystick:
#define JOYSTICK_DEADBAND 30

// PID controller:
#define KP 0.02 // Proportional gain. It is the term that multiplies the light error in order to map it into an angle degree error
#define KD 0.01 //Derivative gain
#define KI 0.001 //Integral gain
#define MAX_INTEGRAL 100.0

// LCD display:
#define LCD_EXPANSION_CHIP_ADDRESS 0x27
#define LCD_N_COLUMNS 16
#define LCD_N_ROWS 2
#define LCD_DISPLAY_PRINT_INTERVAL_MS 200