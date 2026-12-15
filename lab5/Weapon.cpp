#include "Weapon.h"
#include <iostream>

Weapon::Weapon(const std::string& name, int damage, double weight, WeaponType type)
    : name(name), damage(damage), weight(weight), type(type) {
}

Weapon::Weapon() : Weapon("Меч", 10, 2.5, WeaponType::ONEHANDED) {
}

Weapon::~Weapon() {
    std::cout << "Удаляется оружие: " << name
              << ", базовый урон: " << damage
              << ", вес: " << weight
              << ", тип: " << static_cast<int>(type) << std::endl;
}

const std::string& Weapon::GetName() const {
    return name;
}

int Weapon::GetDamage() const {
    return damage;
}

double Weapon::GetWeight() const {
    return weight;
}

WeaponType Weapon::GetType() const {
    return type;
}

void Weapon::SetDamage(int newDamage) {
    damage = newDamage;
}

bool Weapon::IsTooHeavy(double maxWeight) const {
    return maxWeight < weight;
}

double Weapon::TotalWeight(const Weapon& other) const {
    return TotalWeight(other.GetWeight());
}

double Weapon::TotalWeight(double otherWeight) const {
    return weight + otherWeight;
}

bool Weapon::operator>(const Weapon& other) const {
    return GetDamage() > other.GetDamage();
}

bool Weapon::operator<(const Weapon& other) const {
    return GetDamage() < other.GetDamage();
}
