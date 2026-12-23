#pragma once

class Tank{
private:
    double capacity;
    double currentVolume;
    double minVolume;
public:
    Tank(double cap, double current, double min);

    double getCurrentVolume();
    double getLevelPercent();

    bool hasEnoughWater();

    void setVolume(double volume);
    void consumeWater(double volume);
    void addWater(double volume);
};
