#include "turret_servo.h"
#include <Arduino.h>
#include <Servo.h>
#include "config.h"
#include "PIDController.h"

static Servo turretServo; //private global variable
static PIDController servoController(KP, KI, KD, MAX_INTEGRAL);

void initServo(){
    turretServo.attach(SERVO_CONTROL_PIN);
    servoSetAngle(SERVO_CENTER_ANGLE);
}

void servoSetAngle(int angle){
    turretServo.write(constrain(angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE)); //set the angle checking it fits in the correct boundaries
}

void servoCompensateError(int lightError){
    servoSetAngle(turretServo.read() + servoController.calculateCorrection(lightError));
}

void servoFollowJoystick(int xJoystickValue){
    int offset = xJoystickValue - 512; //centering the zero at 512 (value of x when the joystick is not touched). Therefore range from -512 to 511 (before this operation it was from 0 to 1023).

    if(abs(offset) > JOYSTICK_DEADBAND){ //deadband to avoid drifting
        int correction = map(offset, -512, 511, -5, 5); //max 5° every cycle of the loop
        servoSetAngle(turretServo.read() + correction);
    }
}

int servoGetAngle(){
    return turretServo.read();
}