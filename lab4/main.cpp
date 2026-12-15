#include <iostream>
#include "Weapon.h"
#include "Characteristic.h"
#include "MyMath.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Вывод всех полей объекта через геттеры.
void PrintWeapon(const Weapon& weapon) {
    cout << "Название: " << weapon.GetName()
         << ", урон: " << weapon.GetDamage()
         << ", вес: " << weapon.GetWeight() << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Лабораторная 4 | Классы\n";

    // Задание 1. Конструкторы.
    cout << "[1] Конструкторы" << endl;
    Weapon sword;
    Weapon axe("Учебный топор", 18, 5.0);
    PrintWeapon(sword);
    PrintWeapon(axe);

    // Задание 2. Деструктор, методы и перегрузка.
    cout << "\n[2] Деструктор и методы" << endl;
    {
        Weapon bow("Лук", 15, 1.5);
        PrintWeapon(bow);

        Weapon* hammer = new Weapon("Каменный молот", 29, 8.0);
        PrintWeapon(*hammer);

        cout << "Удаление динамического объекта:" << endl;
        delete hammer; // Деструктор вызывается при delete.
        hammer = nullptr;

        cout << "Выход из блока: удаление обычного объекта." << endl;
    } // Деструктор bow вызывается автоматически.

    cout << boolalpha;
    cout << "Топор слишком тяжелый при лимите 3: "
         << axe.IsTooHeavy(3.0) << endl;
    cout << "Топор слишком тяжелый при лимите 5: "
         << axe.IsTooHeavy(5.0) << endl;
    cout << "Топор слишком тяжелый при лимите 6: "
         << axe.IsTooHeavy(6.0) << endl;

    cout << "Суммарный вес топора и меча: "
         << axe.TotalWeight(sword) << endl;
    cout << "Вес топора + 3: " << axe.TotalWeight(3.0) << endl;

    // Задание 3. Определения классов и реализации вынесены в .h и .cpp.
    cout << "\n[3] Разделение на файлы" << endl;
    cout << "Классы подключены через заголовочные файлы." << endl;

    // Задание 4. Инкапсуляция, дружественный класс и статические методы.
    cout << "\n[4] Геттеры, сеттер, friend и static" << endl;
    cout << "Название: " << axe.GetName() << endl;
    cout << "Урон до изменения: " << axe.GetDamage() << endl;
    cout << "Вес: " << axe.GetWeight() << endl;

    axe.SetDamage(30);
    cout << "Урон после изменения: " << axe.GetDamage() << endl;

    Characteristic character(12);
    cout << "Сумма силы и урона: " << character.GetDamage(axe) << endl;

    cout << "Add(12, 3) = " << MyMath::Add(12, 3) << endl;
    cout << "Sub(12, 3) = " << MyMath::Sub(12, 3) << endl;
    cout << "Mult(12, 3) = " << MyMath::Mult(12, 3) << endl;
    cout << "Div(12, 3) = " << MyMath::Div(12, 3) << endl;

    cout << "Количество вызовов MyMath: " << MyMath::GetCallCount() << endl;

    return 0; // Деструкторы axe и sword вызываются в конце main.
}
