#include "MyMath.h"
#include <stdexcept>

// Общее для класса статическое поле.
int MyMath::callCount = 0;

double MyMath::Add(double a, double b) {
    ++callCount;
    return a + b;
}

double MyMath::Sub(double a, double b) {
    ++callCount;
    return a - b;
}

double MyMath::Mult(double a, double b) {
    ++callCount;
    return a * b;
}

double MyMath::Div(double a, double b) {
    ++callCount;
    if (b == 0) {
        throw std::invalid_argument("Деление на ноль невозможно.");
    }
    return a / b;
}

int MyMath::GetCallCount() {
    return callCount;
}
