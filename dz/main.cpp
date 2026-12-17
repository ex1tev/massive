#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int plane;
    double distAB, distBC;
    int weight;
    double bak[2] = { 300, 1000 };
    double dopBak = 100;

    int maxWeight[2] = { 2000, 3000 };
    double consumptionFuel[2][3] =
    {
        { 1, 4, 7 },
        { 2, 4, 6 }
    };

    std::cout << "Выберите самолет 1 или 2: ";
    std::cin >> plane;

    std::cout << "Введите расстояние AB: ";
    std::cin >> distAB;

    std::cout << "Введите расстояние BC: ";
    std::cin >> distBC;

    std::cout << "Введите вес груза(кг): ";
    std::cin >> weight;

    if (plane < 1 || plane > 2)
    {
        std::cout << "Такого самолета нет!\n";
        return 0;
    }

    int id = plane - 1;
    if (weight > maxWeight[id] || weight < 0)
    {
        std::cout << "Самолет не может поднять такой груз!\n";
        return 0;
    }

    int type;
    if (plane == 1)
    {
        if (weight <= 750)
        {
            type = 0;
        }
        else if (weight <= 1500)
        {
            type = 1;
        }
        else
        {
            type = 2;
        }
    }
    else
    {
        if (weight <= 1000)
        {
            type = 0;
        }
        else if (weight <= 2000)
        {
            type = 1;
        }
        else
        {
            type = 2;
        }
    }

    double consumption = consumptionFuel[id][type];

    double fuelAB = distAB * consumption;
    double fuelBC = distBC * consumption;
    double remainingFuel;
    if (plane == 1)
    {

        if (fuelAB > bak[id])
        {
            std::cout << "Невозможно долететь до точки B!\n";
            return 0;
        }
        remainingFuel = bak[id] - fuelAB;
    }

    else
    {
        double totalFuel = bak[id] + dopBak;
        if (fuelAB > totalFuel)
        {
            std::cout << "Невозможно долететь до точки B!\n";
            return 0;
        }
        double usedMainFuel = max(0.0, fuelAB - dopBak);
        remainingFuel = bak[id] - usedMainFuel;
    }

    if (fuelBC > bak[id])
    {
        std::cout << "Невозможно долететь из B в C!\n";
        return 0;
    }

    double refuel = max(0.0, fuelBC - remainingFuel);
    double finalFuel = remainingFuel + refuel - fuelBC;

    std::cout << "\nРасход на участке A-B: " << fuelAB << " л\n";
    std::cout << "Остаток топлива в точке B: " << remainingFuel + refuel << " л\n";
    std::cout << "Расход на участке B-C: " << fuelBC << " л\n";
    std::cout << "Необходимо заправить в точке B: " << refuel << " л\n";
    std::cout << "Остаток топлива после полета: " << finalFuel << " л\n";

    return 0;
}