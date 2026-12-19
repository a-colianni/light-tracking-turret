#pragma once

void initServo();
void servoSetAngle(int angle);
void servoCompensateError(int lightError);
void servoFollowJoystick(int xJoystickValue);
int servoGetAngle();