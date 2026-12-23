#include <windows.h>
#include <iostream>
#include <iomanip>
#include <limits>
#include "pump.h"
#include "tank.h"
#include "controller.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << std::fixed << std::setprecision(2);

    Pump mainPump(PumpMode::Main, 2.2, 0.70, 40.0, 0.1);
    Pump reservePump(PumpMode::Reserve, 2.2, 0.70, 40.0, 0.1);
    Tank tank(10.0, 8.0, 2.0);

    PressureSensor mainPressureSensor;
    PressureSensor reservePressureSensor;

    Valve mainValve;
    Valve reserveValve;

    Controller controller(
        mainPump, reservePump, tank,
        mainPressureSensor, reservePressureSensor,
        mainValve, reserveValve
    );

    const double normalPressure = 3.0;
    const double lowPressure = 1.0;

    std::cout << "===== ХАРАКТЕРИСТИКИ НАСОСНОЙ СТАНЦИИ =====\n";
    std::cout << "Количество насосов: 2\n";
    std::cout << "Мощность каждого насоса: 2.2 кВт\n";
    std::cout << "КПД каждого насоса: 70%\n";
    std::cout << "Объем резервуара: 10.00 м^3\n";
    std::cout << "Начальный объем воды: " << tank.getCurrentVolume() << " м^3\n";
    std::cout << "Минимальный объем воды: 2.00 м^3\n";

    double flow = mainPump.calculateFlow(25.0, 0.055);
    double head = mainPump.calculateHead(flow);
    std::cout << "Расчетный расход: " << flow << " м^3/час\n";
    std::cout << "Расчетный напор: " << head << " м\n";

    int choice;

    while(true){
        std::cout << "\n========== УПРАВЛЕНИЕ СТАНЦИЕЙ ==========\n";
        std::cout << "1. Запустить станцию\n";
        std::cout << "2. Неисправность основного насоса\n";
        std::cout << "3. Неисправность резервного насоса\n";
        std::cout << "4. Восстановить основной насос\n";
        std::cout << "5. Восстановить резервный насос\n";
        std::cout << "6. Недостаточно воды (сухой ход)\n";
        std::cout << "7. Восстановить уровень воды\n";
        std::cout << "8. Показать состояние системы\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите действие: ";

        if(!(std::cin >> choice)){
            std::cout << "Введите номер пункта меню.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch(choice){
        case 1:
            mainPressureSensor.setPressure(normalPressure);
            reservePressureSensor.setPressure(normalPressure);
            std::cout << "\nКоманда: запуск насосной станции.\n";
            controller.update();
            controller.printStatus();
            break;
        case 2:
            mainPressureSensor.setPressure(lowPressure);
            std::cout << "\nСобытие: обнаружено низкое давление после основного насоса.\n";
            std::cout << "Контроллер проверяет резервный насос.\n";
            controller.update();
            controller.printStatus();
            break;
        case 3:
            reservePressureSensor.setPressure(lowPressure);
            std::cout << "\nСобытие: обнаружено низкое давление после резервного насоса.\n";
            if(mainPressureSensor.getPressure() < 2.5){
                std::cout << "АВАРИЯ: оба насоса не обеспечивают требуемое давление. Станция остановлена.\n";
            }else{
                std::cout << "Основной насос продолжает работу; резервный насос недоступен.\n";
            }
            controller.update();
            controller.printStatus();
            break;
        case 4:
            mainPressureSensor.setPressure(normalPressure);
            std::cout << "\nСобытие: основной насос восстановлен.\n";
            controller.update();
            controller.printStatus();
            break;
        case 5:
            reservePressureSensor.setPressure(normalPressure);
            std::cout << "\nСобытие: резервный насос восстановлен.\n";
            controller.update();
            controller.printStatus();
            break;
        case 6:
            tank.setVolume(1.0);
            std::cout << "\nСобытие: уровень воды ниже допустимого. Сработала защита от сухого хода.\n";
            controller.update();
            controller.printStatus();
            break;
        case 7:
            tank.setVolume(8.0);
            std::cout << "\nСобытие: запас воды восстановлен.\n";
            controller.update();
            controller.printStatus();
            break;
        case 8:
            controller.printStatus();
            break;
        case 0:
            std::cout << "\nРабота программы завершена.\n";
            return 0;

        default:
            std::cout << "Такого пункта нет.\n";
            break;
        }
    }
}