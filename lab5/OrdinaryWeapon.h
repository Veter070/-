#ifndef ORDINARY_WEAPON_H
#define ORDINARY_WEAPON_H

#include "Weapon.h"

// Обычное оружие для проверки сравнения с магическим.
// Сам абстрактный Weapon больше нельзя создавать напрямую.
class OrdinaryWeapon : public Weapon {
public:
    using Weapon::Weapon;

    void Attack() override;
};

#endif
