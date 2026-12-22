#include <iostream>
#include "Weapon.h"
#include "OrdinaryWeapon.h"
#include "MagicWeapon.h"
#include "SingleUseWeapon.h"
#include "Characteristic.h"
#include "Player.h"
#include "WeaponHands.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void PrintWeapon(const Weapon& weapon) {
    cout << "Название: " << weapon.GetName()
         << ", урон: " << weapon.GetDamage()
         << ", вес: " << weapon.GetWeight() << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Лабораторная 5 | Наследование\n";

    cout << boolalpha;

    // Задание 1. Перечисления, структуры и наследование.
    cout << "[1] " << endl;

    OrdinaryWeapon sword("Меч", 20, 2.0, WeaponType::ONEHANDED);
    OrdinaryWeapon axe("Топор", 35, 5.0, WeaponType::TWOHANDED);
    OrdinaryWeapon bow("Лук", 15, 1.5, WeaponType::BOW);
    SingleUseWeapon crossbow;
    MagicWeapon defaultMagic;
    MagicWeapon magic("Лунный лук", 12, 2.5, WeaponType::BOW, 17);

    const Weapon* weapons[] = {&sword, &axe, &bow, &crossbow};
    for (const Weapon* weapon : weapons) {
        WeaponType type = weapon->GetType();
        if (type == WeaponType::ONEHANDED) {
            cout << "Одноручное оружие" << endl;
        } else if (type == WeaponType::TWOHANDED) {
            cout << "Двуручное оружие" << endl;
        } else if (type == WeaponType::BOW) {
            cout << "Лук" << endl;
        } else if (type == WeaponType::CROSSBOW) {
            cout << "Арбалет" << endl;
        }
    }

    // Тестовые данные, не реальные учетные данные.
    Player player{1, "luna", "training_only"};
    player.Print();

    cout << "Магическое оружие по умолчанию:" << endl;
    PrintWeapon(defaultMagic);
    cout << "Дополнительный урон: " << defaultMagic.GetExtraDamage() << endl;

    cout << "Магическое оружие с параметрами:" << endl;
    PrintWeapon(magic);
    cout << "Дополнительный урон: " << magic.GetExtraDamage() << endl;
    cout << "Слишком тяжелое при лимите 2: " << magic.IsTooHeavy(2) << endl;
    cout << "Суммарный вес с мечом: " << magic.TotalWeight(sword) << endl;

    // Задание 2. Виртуальные функции и сравнение.
    cout << "\n[2] " << endl;
    const Weapon& baseRef = magic;
    cout << "Базовый урон: " << magic.Weapon::GetDamage() << endl;
    cout << "Полный урон через ссылку Weapon: " << baseRef.GetDamage() << endl;
    cout << "magic > sword: " << (magic > sword) << endl;
    cout << "sword < magic: " << (sword < magic) << endl;
    cout << "magic < axe: " << (magic < axe) << endl;
    cout << "axe > defaultMagic: " << (axe > defaultMagic) << endl;
    cout << "sword < axe: " << (sword < axe) << endl;

    // Задание 3. Абстрактный класс и шаблоны.
    cout << "\n[3] " << endl;

    // Проверка ошибки компиляции: make abstract-check.
#ifdef CHECK_ABSTRACT_ERROR
    Weapon impossible;
#endif

    magic.Attack();

    cout << "Одноразовое оружие использовано: " << crossbow.IsUsed() << endl;
    crossbow.Attack();
    cout << "Одноразовое оружие использовано: " << crossbow.IsUsed() << endl;
    crossbow.Attack();

    // Хранение объектов разных дочерних классов.
    WeaponHands<OrdinaryWeapon, MagicWeapon> hands(sword, magic);
    cout << "Левая рука: " << hands.GetLeft().GetName()
         << ", правая рука: " << hands.GetRight().GetName() << endl;
    hands.SetLeft(axe);
    hands.SetRight(defaultMagic);
    cout << "После SET: " << hands.GetLeft().GetName()
         << ", " << hands.GetRight().GetName() << endl;

    // Хранение целочисленных идентификаторов.
    WeaponHands<int, int> ids(101, 202);
    cout << "ID оружия: " << ids.GetLeft() << ", " << ids.GetRight() << endl;
    ids.SetLeft(303);
    ids.SetRight(404);
    cout << "ID после SET: " << ids.GetLeft() << ", " << ids.GetRight() << endl;

    // Смешанный вариант: объект оружия и целое число.
    WeaponHands<MagicWeapon, int> mixed(magic, 505);
    cout << "Смешанный шаблон: " << mixed.GetLeft().GetName()
         << ", ID: " << mixed.GetRight() << endl;
    mixed.SetLeft(defaultMagic);
    mixed.SetRight(606);
    cout << "Смешанный после SET: " << mixed.GetLeft().GetName()
         << ", ID: " << mixed.GetRight() << endl;

    return 0;
}
