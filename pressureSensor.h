#pragma once

class PressureSensor{
private:
    double pressure;
public:
    PressureSensor();

    double getPressure();
    void setPressure(double value);
};