#pragma once

void initServo();
void setServoAngle(int angle);
void servoCompensateError(int lightError);
void servoFollowJoystick(int xJoystickValue);