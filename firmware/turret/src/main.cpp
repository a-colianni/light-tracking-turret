#include <Arduino.h>

#define PHOTORESISTOR_RIGHT A0
#define PHOTORESISTOR_LEFT A1

unsigned long prevTime = 0; //initializing a global variable to use in the loop

typedef struct{
    int right;
    int left;
} LightReadings;

LightReadings readPhotoresistors();

void setup() {
    Serial.begin(9600);
}

void loop() {
    unsigned long currTime = millis();

    if(currTime - prevTime >= 200){ //read every 200 ms
        prevTime = currTime;

        LightReadings lightData = readPhotoresistors();

        Serial.print("\nLeft: ");
        Serial.println(lightData.left);
        Serial.print("Right: ");
        Serial.println(lightData.right);
    }

}


LightReadings readPhotoresistors(){
    LightReadings lightData;
    lightData.left = analogRead(PHOTORESISTOR_LEFT);
    lightData.right = analogRead(PHOTORESISTOR_RIGHT);

    return lightData;
}