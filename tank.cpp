#include "tank.h"

Tank::Tank(double cap, double current, double min){
    capacity = cap;
    currentVolume = current;
    minVolume = min;
    
    if(capacity <= 0) capacity = 1;
    
    if(minVolume < 0) minVolume = 0;
    
    if(minVolume > capacity) minVolume = capacity;
    
    setVolume(current);
}

double Tank::getCurrentVolume(){
    return currentVolume;
}

double Tank::getLevelPercent(){
    return (currentVolume / capacity) * 100.0;
}

bool Tank::hasEnoughWater(){
    return currentVolume > minVolume;
}

void Tank::setVolume(double volume){
    if(volume < 0) volume = 0;

    if(volume > capacity) volume = capacity;

    currentVolume = volume;
}

void Tank::consumeWater(double volume){
    if(volume > 0){
        currentVolume -= volume;

        if(currentVolume < 0) currentVolume = 0;
    }
}

void Tank::addWater(double volume){
    if(volume > 0){
        currentVolume += volume;

        if(currentVolume > capacity) currentVolume = capacity;
    }
}
