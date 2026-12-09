#include "sensors.h"
#include <Arduino.h>
#include "config.h"

LightReadings readPhotoresistors(){
    LightReadings lightData;
    lightData.left = analogRead(PHOTORESISTOR_LEFT);
    lightData.right = analogRead(PHOTORESISTOR_RIGHT);

    return lightData;
}

int getLightError(LightReadings data){
    int e = data.right - data.left;
    return (abs(e) > LIGHT_ERROR_GUARDBAND) ? e : 0;
}