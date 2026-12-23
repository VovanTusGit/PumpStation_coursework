#pragma once

class Valve{
private:
    bool isOpen;
public:
    Valve();

    void open();
    void close();

    bool getState();
};
