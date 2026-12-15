#include "MagicWeapon.h"
#include <iostream>

MagicWeapon::MagicWeapon(const std::string& name, int damage, double weight,
                         WeaponType type, int extraDamage)
    : Weapon(name, damage, weight, type), extraDamage(extraDamage) {
}

MagicWeapon::MagicWeapon()
    : MagicWeapon("Магический меч", 10, 2.5, WeaponType::ONEHANDED, 5) {
}

int MagicWeapon::GetExtraDamage() const {
    return extraDamage;
}

int MagicWeapon::GetDamage() const {
    return Weapon::GetDamage() + extraDamage;
}

void MagicWeapon::Attack() {
    std::cout << "Атакуем магическим оружием" << std::endl;
}
