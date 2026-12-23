#include "pump.h"
#include <cmath>

Pump::Pump(PumpMode m, double p, double ef, double h, double a){
    mode = m;
    state = PumpState::Stopped;
    power = p;
    efficiency = ef;
    maxHead = h;
    coefficient = a;
}

bool Pump::start(){
    if(state == PumpState::Fault) return false;

    state = PumpState::Running;
    return true;
}

void Pump::stop(){
    if(state != PumpState::Fault) state = PumpState::Stopped;
}

void Pump::setFault(){
    state = PumpState::Fault;
}

void Pump::clearFault(){
    state = PumpState::Stopped;
}

double Pump::calculateHead(double flow){
    double head = maxHead - coefficient * flow * flow;

    if(head < 0) head = 0;

    return head;
}

double Pump::calculateFlow(double staticHead, double resistance){ 
    if(staticHead >= maxHead || resistance < 0) return 0.0;

    double flow = sqrt((maxHead - staticHead) / (coefficient + resistance));

    return flow;
}

PumpMode Pump::getMode(){
    return mode;
}

PumpState Pump::getState(){
    return state;
}

double Pump::getPower(){
    return power;
}

double Pump::getEfficiency(){
    return efficiency;
}