#pragma once

#include "pump.h"
#include "tank.h"
#include "pressureSensor.h"
#include "valve.h"

class Controller{
private:
    Pump& mainPump;
    Pump& reservePump;
    Tank& tank;

    PressureSensor& mainPressureSensor;
    PressureSensor& reservePressureSensor;

    Valve& mainValve;
    Valve& reserveValve;

public:
    Controller(Pump& main, Pump& reserve, Tank& t, PressureSensor& mainSensor, PressureSensor& reserveSensor, Valve& mainV, Valve& reserveV);

    void update();
    void printStatus();
};
