#pragma once

enum class PumpMode{
    Main,
    Reserve
};

enum class PumpState{
    Running,
    Stopped,
    Fault
};

class Pump{
private:
    PumpMode mode;
    PumpState state;

    double power;
    double efficiency;
    double maxHead;
    double coefficient;
public:
    Pump(PumpMode m, double p, double ef, double h, double a);

    bool start();
    void stop();
    void setFault();
    void clearFault();

    double calculateHead(double flow);
    double calculateFlow(double staticHead, double resistance);

    PumpMode getMode();
    PumpState getState();

    double getPower();
    double getEfficiency();
};
