#ifndef MAGIC_WEAPON_H
#define MAGIC_WEAPON_H

#include "Weapon.h"

class MagicWeapon : public Weapon {
private:
    int extraDamage;

public:
    MagicWeapon(const std::string& name, int damage, double weight,
                WeaponType type, int extraDamage);
    MagicWeapon();

    int GetExtraDamage() const;
    int GetDamage() const override;
    void Attack() override;
};

#endif
