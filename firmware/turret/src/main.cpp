#include <Arduino.h>

#define PHOTORESISTOR_DX A0
#define PHOTORESISTOR_SX A1

unsigned long prevTime = millis();

void setup() {
    Serial.begin(9600);
}

void loop() {
    unsigned long currTime;
    int lightSx, lightDx;

    if((currTime = millis() - prevTime) >= 200){ //read every 200 ms
        prevTime = currTime;

        lightSx = analogRead(PHOTORESISTOR_SX);
        lightDx = analogRead(PHOTORESISTOR_DX);

        Serial.print("\nDx: ");
        Serial.println(lightDx);
        Serial.print("Sx: ");
        Serial.println(lightSx);
    }

}
