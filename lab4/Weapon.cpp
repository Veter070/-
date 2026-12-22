#include "Weapon.h"
#include <iostream>

// Конструктор с параметрами и списком инициализации.
Weapon::Weapon(const std::string& name, int damage, double weight)
    : name(name), damage(damage), weight(weight) {
}

// Делегирующий конструктор с параметрами по умолчанию.
Weapon::Weapon() : Weapon("Меч", 10, 2.5) {
}

// Деструктор выводит данные удаляемого объекта.
Weapon::~Weapon() {
    std::cout << "Удаляется оружие: " << name
              << ", урон: " << damage
              << ", вес: " << weight << std::endl;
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

void Weapon::SetDamage(int newDamage) {
    damage = newDamage;
}

bool Weapon::IsTooHeavy(double maxWeight) const {
    return maxWeight < weight;
}

double Weapon::TotalWeight(const Weapon& other) const {
    return TotalWeight(other.weight);
}

double Weapon::TotalWeight(double otherWeight) const {
    return weight + otherWeight;
}
