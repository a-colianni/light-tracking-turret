#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "turret_servo.h"

unsigned long prevSamplingTime = 0; //initializing a global variable to use in the loop
unsigned long prevServoTestTime = 0;
int testIndex = 0;

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);

    initServo(); //initializing the servo motor
}

void loop() {
    unsigned long currTime = millis();

    if(currTime - prevSamplingTime >= READ_INTERVAL_MS){ //read every READ_INTERVAL_MS ms
        prevSamplingTime = currTime;

        LightReadings lightData = readPhotoresistors();

        Serial.print("\nLeft: ");
        Serial.println(lightData.left);
        Serial.print("Right: ");
        Serial.println(lightData.right);
    }

    static const int nTestAngles = 5;
    static const int testAngles[nTestAngles] = {50, 80, 5, 175, 200};

    if(currTime - prevServoTestTime >= SERVO_TEST_INTERVAL_MS){
        prevServoTestTime = currTime;

        setServoAngle(testAngles[testIndex]);
        testIndex = (testIndex + 1) % nTestAngles;
    }

}
