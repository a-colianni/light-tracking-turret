#pragma once

#include <Arduino.h>

typedef struct{
    int right;
    int left;
} LightReadings;

LightReadings readPhotoresistors();

int getLightError(LightReadings data);