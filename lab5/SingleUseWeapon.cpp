#include "SingleUseWeapon.h"
#include <iostream>

SingleUseWeapon::SingleUseWeapon(const std::string& name, int damage,
                                 double weight, WeaponType type)
    : Weapon(name, damage, weight, type), used(false) {
}

SingleUseWeapon::SingleUseWeapon()
    : SingleUseWeapon("Одноразовый арбалет", 30, 3.0, WeaponType::CROSSBOW) {
}

bool SingleUseWeapon::IsUsed() const {
    return used;
}

void SingleUseWeapon::Attack() {
    if (used) {
        std::cout << "Оружие уже было использовано" << std::endl;
    } else {
        std::cout << "Атакуем одноразовым оружием" << std::endl;
        used = true;
    }
}
