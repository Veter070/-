#ifndef WEAPON_H
#define WEAPON_H

#include <string>

enum class WeaponType {
    ONEHANDED,
    TWOHANDED,
    BOW,
    CROSSBOW
};

class Characteristic;

class Weapon {
private:
    std::string name;
    int damage;
    double weight;
    WeaponType type;

    friend class Characteristic;

public:
    Weapon(const std::string& name, int damage, double weight, WeaponType type);
    Weapon();
    virtual ~Weapon();

    const std::string& GetName() const;
    virtual int GetDamage() const;
    double GetWeight() const;
    WeaponType GetType() const;
    void SetDamage(int newDamage);

    bool IsTooHeavy(double maxWeight) const;
    double TotalWeight(const Weapon& other) const;
    double TotalWeight(double otherWeight) const;

    // Сравнение по урону с учетом виртуального GetDamage.
    bool operator>(const Weapon& other) const;
    bool operator<(const Weapon& other) const;

    // Чисто виртуальная функция делает Weapon абстрактным.
    virtual void Attack() = 0;
};

#endif
