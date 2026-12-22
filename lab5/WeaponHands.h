#ifndef WEAPON_HANDS_H
#define WEAPON_HANDS_H

// Шаблон с двумя независимыми типами данных.
template <typename LeftType, typename RightType>
class WeaponHands {
private:
    LeftType left;
    RightType right;

public:
    WeaponHands(const LeftType& left, const RightType& right)
        : left(left), right(right) {
    }

    const LeftType& GetLeft() const {
        return left;
    }

    const RightType& GetRight() const {
        return right;
    }

    void SetLeft(const LeftType& value) {
        left = value;
    }

    void SetRight(const RightType& value) {
        right = value;
    }
};

#endif
