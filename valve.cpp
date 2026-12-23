#include "valve.h"

Valve::Valve(){
    isOpen = false;
}

void Valve::open(){
    isOpen = true;
}

void Valve::close(){
    isOpen = false;
}

bool Valve::getState(){
    return isOpen;
}