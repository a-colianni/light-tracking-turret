#include "PIDController.h"
#include <Arduino.h>

PIDController::PIDController(double kp, double ki, double kd, int maxIntegral) : kp(kp), ki(ki), kd(kd), maxIntegral(maxIntegral), previousError(0), integral(0){}

int PIDController::calculateCorrection(int lightError){
    
    integral = constrain(integral + lightError, -maxIntegral, maxIntegral);
    
    int derivative = lightError - previousError;

    int correction = (int)(lightError * kp + derivative * kd + integral * ki);

    previousError = lightError;

    return correction;
}
