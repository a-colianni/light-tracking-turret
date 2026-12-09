#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "turret_servo.h"

unsigned long prevSamplingTime = 0; //initializing a global variable to use in the loop

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);

    initServo(); //initializing the servo motor
}

void loop() {
    unsigned long currTime = millis();

    if(currTime - prevSamplingTime >= READ_INTERVAL_MS){ //read every READ_INTERVAL_MS ms
        prevSamplingTime = currTime;

        LightReadings lightData = readPhotoresistors();

        int error = getLightError(lightData);

        Serial.print("\nError: ");
        Serial.println(error);

        if(error){
            servoCompensateError(error);
        }
    }

}
