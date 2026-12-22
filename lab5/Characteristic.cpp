#include "Characteristic.h"

Characteristic::Characteristic(int strength) : strength(strength) {
}

int Characteristic::GetDamage(const Weapon& weapon) const {
    // Доступ к закрытому полю благодаря friend class.
    return strength + weapon.damage;
}
