#pragma once

#include <Arduino.h>

void initServo();
void setServoAngle(int angle);
void servoCompensateError(int lightError);