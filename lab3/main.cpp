#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Суммирование элементов массива: end указывает за последний элемент.
int sumArray(const int* begin, const int* end) {
    int sum = 0;
    for (const int* ptr = begin; ptr != end; ++ptr) {
        sum += *ptr;
    }
    return sum;
}

// Функция сложения двух чисел.
int add(int a, int b) {
    return a + b;
}

// Функция вычитания двух чисел.
int subtract(int a, int b) {
    return a - b;
}

// Тип указателя на функцию, принимающую два int и возвращающую int.
using Operation = int (*)(int, int);

// Выбор функции по знаку операции.
Operation getOperation(char sign) {
    if (sign == '+') {
        return &add;
    }
    if (sign == '-') {
        return &subtract;
    }
    return nullptr; // Неизвестный знак операции.
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Лабораторная 3 | Указатели\n";

    // Задание 1. Указатели.
    cout << "[1] \n";

    int value = 10;
    int* ptr = &value;

    cout << "Адрес переменной: " << ptr << endl;
    cout << "Адрес самого указателя: " << &ptr << endl;
    cout << "Значение по адресу: " << *ptr << endl;

    *ptr = 25; // Изменяем переменную разыменованием указателя.
    cout << "Новое значение value: " << value << endl;

    int array[] = {8, -2, 0, 6, 3};
    int* arrayPtr = array; // Указатель на первый элемент массива.

    cout << "Элементы массива: ";
    for (int i = 0; i < 5; ++i) {
        cout << *(arrayPtr + i) << ' ';
    }
    cout << endl;

    int number = 5;
    int* const constPtr = &number; // Адрес неизменяем, значение изменяемо.

    cout << "До изменения number = " << number << endl;
    *constPtr = 15;
    cout << "После изменения number = " << number << endl;

    // Намеренная ошибка: нельзя присвоить константному указателю новый адрес.
    // При обычной сборке строка отключена. Проверка: make pointer-check.
#ifdef CHECK_CONST_POINTER_ERROR
    constPtr = &value;
#endif

    // Задание 2. Указатели на массивы и функции, динамическая память.
    cout << "\n[2] \n";

    // Передаем указатель на первый элемент и указатель за последний элемент.
    cout << "Сумма массива: " << sumArray(array, array + 5) << endl;

    Operation operation = getOperation('+');
    if (operation != nullptr) {
        cout << "12 + 4 = " << operation(12, 4) << endl;
    }

    operation = getOperation('-');
    if (operation != nullptr) {
        cout << "12 - 4 = " << operation(12, 4) << endl;
    }

    float* dynamicPtr = new float(20.84f); // Выделяем память и задаем значение.
    cout << "Адрес динамической переменной: " << dynamicPtr << endl;
    cout << "Значение динамической переменной: " << *dynamicPtr << endl;

    delete dynamicPtr; // Освобождаем выделенную память.
    dynamicPtr = nullptr; // Убираем висячий указатель.
    cout << "Динамическая память освобождена." << endl;

    return 0;
}
