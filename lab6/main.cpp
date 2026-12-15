#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <ctime>
#include "BirthYearException.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Проверяем, что пользователь ввел именно целое число.
bool ReadInteger(int& number) {
    string input;
    if (!(cin >> input)) {
        return false;
    }

    istringstream stream(input);
    char extra;
    return (stream >> number) && !(stream >> extra);
}

// Получаем текущий год из системного времени.
int GetCurrentYear() {
    time_t now = time(nullptr);
    const tm* local = localtime(&now);
    if (local == nullptr) {
        throw runtime_error("Не удалось определить текущий год.");
    }
    return local->tm_year + 1900;
}

// Проверка года рождения с использованием собственного исключения.
void CheckBirthYear(int year, int currentYear) {
    // Отрицательный год проверяем первым: он тоже меньше 1850.
    if (year < 0) {
        throw BirthYearException(BirthYearError::NEGATIVE);
    }
    if (year < 1850) {
        throw BirthYearException(BirthYearError::TOO_OLD);
    }
    if (year > currentYear) {
        throw BirthYearException(BirthYearError::FUTURE);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Лабораторная 6 | Исключения\n";

    // Задания 1–2. Вывод числа в текстовом виде и обработка исключения.
    cout << "Введите число 1, 2 или 3: ";
    try {
        int number;
        if (!ReadInteger(number)) {
            throw invalid_argument("Некорректное значение");
        }

        const string words[] = {"Один", "Два", "Три"};
        if (number < 1 || number > 3) {
            throw invalid_argument("Некорректное значение");
        }
        cout << words[number - 1] << endl;
    } catch (const invalid_argument& error) {
        cout << error.what() << endl;
    }

    // Задания 3–8. Проверка года рождения и собственный класс исключений.
    cout << "Введите год своего рождения: ";
    try {
        int year;
        if (!ReadInteger(year)) {
            throw BirthYearException(BirthYearError::INVALID_INPUT);
        }

        CheckBirthYear(year, GetCurrentYear());
        cout << "Спасибо!" << endl;
    } catch (const BirthYearException& error) {
        cout << error.what() << endl;
    } catch (const exception& error) {
        cout << error.what() << endl;
        return 1;
    }

    return 0;
}
