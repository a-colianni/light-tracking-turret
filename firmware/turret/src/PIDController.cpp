#include "PIDController.h"
#include <Arduino.h>

PIDController::PIDController(double kp, double ki, double kd, int maxIntegral) : kp(kp), ki(ki), kd(kd), maxIntegral(maxIntegral), previousError(0), integral(0){}

int PIDController::calculateCorrection(int error){
    
    integral = constrain(integral + error, -maxIntegral, maxIntegral);
    
    int derivative = error - previousError;

    int correction = (int)(error * kp + derivative * kd + integral * ki);

    previousError = error;

    return correction;
}
