#include "sensors.h"
#include <Arduino.h>
#include "config.h"

LightReadings readPhotoresistors(){
    LightReadings lightData;
    lightData.left = analogRead(PHOTORESISTOR_LEFT);
    lightData.right = analogRead(PHOTORESISTOR_RIGHT);

    return lightData;
}