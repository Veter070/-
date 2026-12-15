#include <iostream>
#include <limits>
#include "static_sum.h"
#ifdef _WIN32
#define NOMINMAX // Не допускаем конфликта с numeric_limits::max().
#include <windows.h>
#endif

using namespace std;

// Макрос суммы двух чисел. Скобки сохраняют приоритет операций.
#define SUM(a, b) ((a) + (b))

// Сумма целых чисел от 1 до n. Для n <= 0 возвращаем 0.
long long sumTo(int n = 1) {
    long long result = 0;
    for (long long i = 1; i <= n; ++i) {
        result += i;
    }
    return result;
}

// Возвращаем два результата через ссылки.
void sumAndProduct(int a, int b, int& sum, int& product) {
    sum = a + b;
    product = a * b;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Лабораторная 2 | Калькулятор и массивы\n";

    // Часть 1. Ввод, условия и switch-case.
    cout << "[1] \n";
    double a, b;
    cout << "Введите два числа: ";
    if (!(cin >> a >> b)) {
        cout << "Ошибка ввода чисел.\n";
        return 1;
    }

    cout << "Среднее арифметическое: " << (a + b) / 2 << endl;
    char operation;
    cout << "Введите знак операции (+, -, *, /): ";
    if (!(cin >> operation)) {
        return 1;
    }

    // Первоначальный вариант с условным оператором if-else.
    /*
    if (operation == '+') {
        cout << "Результат: " << a + b << endl;
    } else if (operation == '-') {
        cout << "Результат: " << a - b << endl;
    } else if (operation == '*') {
        cout << "Результат: " << a * b << endl;
    } else if (operation == '/') {
        if (b != 0) {
            cout << "Результат: " << a / b << endl;
        } else {
            cout << "Деление на ноль невозможно." << endl;
        }
    } else {
        cout << "Неизвестная операция." << endl;
    }
    */

    // Тот же алгоритм с использованием switch-case.
    switch (operation) {
        case '+':
            cout << "Результат: " << a + b << endl;
            break;
        case '-':
            cout << "Результат: " << a - b << endl;
            break;
        case '*':
            cout << "Результат: " << a * b << endl;
            break;
        case '/':
            if (b != 0) {
                cout << "Результат: " << a / b << endl;
            } else {
                cout << "Деление на ноль невозможно." << endl;
            }
            break;
        default:
            cout << "Неизвестная операция." << endl;
    }

    // Часть 2. Циклы и одномерные массивы.
    cout << "\n[2] \n";
    int n;
    while (true) {
        cout << "Введите целое положительное число: ";
        if (cin >> n) {
            if (n > 0) {
                break;
            }
        } else {
            if (cin.eof()) {
                return 1;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Нужно ввести положительное целое число.\n";
    }

    long long total = 0;
    for (long long i = 1; i <= n; ++i) {
        if (i > 1) cout << " + ";
        cout << i;
        total += i;
    }
    cout << " = " << total << endl;

    int array[10] = {4, 7, 2, 9, 6, 1, 8, 3, 10, 5};
    cout << "Массив: ";
    for (int i = 0; i < 10; ++i) {
        cout << array[i] << ' ';
    }
    cout << endl;

    cout << "Элементы с четными индексами: ";
    for (int i = 0; i < 10; ++i) {
        if (i % 2 == 0) {
            cout << array[i] << ' ';
        }
    }
    cout << endl;

    int oddSum = 0;
    for (int i = 0; i < 10; ++i) {
        if (i % 2 != 0) {
            oddSum += array[i];
        }
    }
    cout << "Сумма элементов с нечетными индексами: " << oddSum << endl;

    // Часть 3. Двумерные массивы, ссылки, функции и область видимости.
    cout << "\n[3] \n";
    int matrix[2][3] = {{2, 4, 6}, {3, 1, 5}};
    int matrixSum = 0;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            matrixSum += matrix[i][j];
        }
    }
    cout << "Сумма элементов матрицы: " << matrixSum << endl;

    int columnSums[3] = {0, 0, 0};
    for (int j = 0; j < 3; ++j) {
        for (int i = 0; i < 2; ++i) {
            columnSums[j] += matrix[i][j];
        }
    }
    cout << "Суммы столбцов: ";
    for (int j = 0; j < 3; ++j) {
        cout << columnSums[j] << ' ';
    }
    cout << endl;

    float value = 20.84f;
    float& ref1 = value;
    float& ref2 = value;
    ref1 = 35.5f;
    cout << "value = " << value << ", ref1 = " << ref1
         << ", ref2 = " << ref2 << endl;

    cout << "sumTo(-3) = " << sumTo(-3) << endl;
    cout << "sumTo(0) = " << sumTo(0) << endl;
    cout << "sumTo(4) = " << sumTo(4) << endl;
    cout << "sumTo() = " << sumTo() << endl;

    int sum = 0;
    int product = 0;
    cout << "До вызова: sum = " << sum << ", product = " << product << endl;
    sumAndProduct(4, 5, sum, product);
    cout << "После вызова: sum = " << sum << ", product = " << product << endl;

    int outside = 10;
    cout << "Внешняя переменная: " << outside << endl;
    for (int i = 0; i < 3; ++i) {
        int inside = 20;
        cout << "outside = " << outside << ", inside = " << inside << endl;
    }

    // При обычной сборке эта строка отключена, чтобы программа работала.
    // Для проверки ошибки области видимости: make scope-check.
#ifdef CHECK_SCOPE_ERROR
    cout << inside << endl; // Ошибка: inside объявлена только внутри цикла.
#endif

    // Часть 4. Статическая переменная, пространство имен и макрос.
    cout << "\n[4] \n";
    lab::printStaticSum(5);
    lab::printStaticSum(10);
    lab::printStaticSum(3);
    cout << "SUM(7, 8) = " << SUM(7, 8) << endl;

    return 0;
}
