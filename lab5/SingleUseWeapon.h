#ifndef SINGLE_USE_WEAPON_H
#define SINGLE_USE_WEAPON_H

#include "Weapon.h"

class SingleUseWeapon : public Weapon {
private:
    bool used;

public:
    SingleUseWeapon(const std::string& name, int damage, double weight, WeaponType type);
    SingleUseWeapon();

    bool IsUsed() const;
    void Attack() override;
};

#endif
