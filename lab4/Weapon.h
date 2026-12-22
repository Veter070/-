#ifndef WEAPON_H
#define WEAPON_H

#include <string>

class Characteristic;

class Weapon {
private:
    std::string name;
    int damage;
    double weight;

    // Класс Characteristic имеет доступ к закрытым полям Weapon.
    friend class Characteristic;

public:
    Weapon(const std::string& name, int damage, double weight);
    Weapon();
    ~Weapon();

    // Геттеры и сеттер урона.
    const std::string& GetName() const;
    int GetDamage() const;
    double GetWeight() const;
    void SetDamage(int newDamage);

    // true означает, что оружие слишком тяжелое.
    bool IsTooHeavy(double maxWeight) const;

    // Перегруженные методы расчета суммарного веса.
    double TotalWeight(const Weapon& other) const;
    double TotalWeight(double otherWeight) const;
};

#endif
