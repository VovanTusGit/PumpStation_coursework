#include "pressureSensor.h"

PressureSensor::PressureSensor(){
    pressure = 0.0;
}

double PressureSensor::getPressure(){
    return pressure;
}

void PressureSensor::setPressure(double value){
    if(value >= 0) pressure = value;
}