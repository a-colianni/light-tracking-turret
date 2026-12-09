#pragma once

class PIDController{
private:
    double kp, ki, kd;
    int previousError, integral, maxIntegral;

public:
    // Constructor:
    PIDController(double kp, double ki, double kd, int maxIntegral);

    // Method to calculate the correction that has to be applied to the angle of the servo
    int calculateCorrection(int lightError);

};