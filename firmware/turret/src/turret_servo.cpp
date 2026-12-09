#include "turret_servo.h"
#include <Arduino.h>
#include <Servo.h>
#include "config.h"
#include "PIDController.h"

static Servo turretServo; //private global variable
static PIDController servoController(KP, KI, KD, MAX_INTEGRAL);

void initServo(){
    turretServo.attach(SERVO_CONTROL_PIN);
    setServoAngle(SERVO_CENTER_ANGLE);
}

void setServoAngle(int angle){
    turretServo.write(constrain(angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE)); //set the angle checking it fits in the correct boundaries
}

void servoCompensateError(int lightError){
    setServoAngle(turretServo.read() + servoController.calculateCorrection(lightError));
}