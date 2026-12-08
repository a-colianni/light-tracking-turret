#include <Arduino.h>
#include "config.h"
#include "sensors.h"

unsigned long prevTime = 0; //initializing a global variable to use in the loop

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
}

void loop() {
    unsigned long currTime = millis();

    if(currTime - prevTime >= READ_INTERVAL_MS){ //read every READ_INTERVAL_MS ms
        prevTime = currTime;

        LightReadings lightData = readPhotoresistors();

        Serial.print("\nLeft: ");
        Serial.println(lightData.left);
        Serial.print("Right: ");
        Serial.println(lightData.right);
    }

}
