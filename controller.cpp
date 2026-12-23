#include "controller.h"
#include <iostream>

Controller::Controller(Pump& main, Pump& reserve, Tank& t, PressureSensor& mainSensor, PressureSensor& reserveSensor, Valve& mainV, Valve& reserveV) :
    mainPump(main),
    reservePump(reserve),
    tank(t),
    mainPressureSensor(mainSensor),
    reservePressureSensor(reserveSensor),
    mainValve(mainV),
    reserveValve(reserveV) {
}

void Controller::update() {
    const double minPressure = 2.5;

    if(!tank.hasEnoughWater()){
        mainPump.stop();
        reservePump.stop();
        mainValve.close();
        reserveValve.close();
        return;
    }

    if(mainPressureSensor.getPressure() >= minPressure &&  mainPump.getState() != PumpState::Fault){
        mainValve.open();
        mainPump.start();

        reservePump.stop();
        reserveValve.close();
        return;
    }

    mainPump.stop();
    mainValve.close();

    if(reservePressureSensor.getPressure() >= minPressure && reservePump.getState() != PumpState::Fault){
        reserveValve.open();
        reservePump.start();
    }else{
        reservePump.stop();
        reserveValve.close();
    }
}

void Controller::printStatus(){
    std::cout << "\n===== СОСТОЯНИЕ НАСОСНОЙ СТАНЦИИ =====\n";
    std::cout << "Уровень воды: " << tank.getLevelPercent() << "%\n";
    std::cout << "Объем воды: " << tank.getCurrentVolume() << " м^3\n";

    std::cout << "Основной насос: ";
    if(mainPump.getState() == PumpState::Running)
        std::cout << "работает\n";
    else if(mainPump.getState() == PumpState::Stopped)
        std::cout << "остановлен\n";
    else
        std::cout << "неисправен\n";

    std::cout << "Резервный насос: ";
    if(reservePump.getState() == PumpState::Running)
        std::cout << "работает\n";
    else if(reservePump.getState() == PumpState::Stopped)
        std::cout << "остановлен\n";
    else
        std::cout << "неисправен\n";

    std::cout << "Давление после основного насоса: " << mainPressureSensor.getPressure() << " бар\n";
    std::cout << "Давление после резервного насоса: " << reservePressureSensor.getPressure() << " бар\n";

    std::cout << "Задвижка основного насоса: " << (mainValve.getState() ? "открыта" : "закрыта") << "\n";
    std::cout << "Задвижка резервного насоса: " << (reserveValve.getState() ? "открыта" : "закрыта") << "\n";

    if(!tank.hasEnoughWater()) {
        std::cout << "Авария: недостаточно воды, станция остановлена.\n";
    }else if(mainPump.getState() != PumpState::Running && reservePump.getState() != PumpState::Running) {
        std::cout << "Авария: ни один насос не обеспечивает подачу воды.\n";
    }else if(mainPump.getState() == PumpState::Running) {
        std::cout << "Режим: основной насос.\n";
    }else{
        std::cout << "Режим: резервный насос.\n";
    }
}
