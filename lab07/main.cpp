#include <iostream>
#include <string>
#include <regex>
#include <codecvt>
#include <locale>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <vector>
#include "Settings.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// UTF-32 позволяет работать с символами, а не отдельными байтами UTF-8.
void StringTask(const string& input) {
    wstring_convert<codecvt_utf8<char32_t>, char32_t> converter;
    try {
        u32string chars = converter.from_bytes(input);

        cout << "Подстрока со 2-го по 4-й символ: ";
        if (chars.size() >= 2) {
            cout << converter.to_bytes(chars.substr(1, 3));
        }
        cout << endl;

        size_t pos = chars.find(U'a');
        if (pos != u32string::npos) {
            cout << "Индекс первого вхождения a: " << pos << endl;
        } else {
            cout << "Символа a не найдено" << endl;
        }
    } catch (const range_error&) {
        cout << "Некорректная кодировка строки." << endl;
    }
}

// Проверяем имя: 2–32 буквы русского или английского алфавита,
// первая обязательно заглавная.
bool IsValidName(const string& name) {
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    const wregex namePattern(L"^[A-ZА-ЯЁ][A-Za-zА-Яа-яЁё]{1,31}$");
    try {
        return regex_match(converter.from_bytes(name), namePattern);
    } catch (const range_error&) {
        return false;
    }
}

void PrintEmails() {
    string text = "Напишите на atlas@example.org, team@example.net "
                  "или lab+cpp@example.com.";
    const regex emailPattern(R"([A-Za-z0-9._%+\-]+@[A-Za-z0-9\-]+(?:\.[A-Za-z0-9\-]+)*\.[A-Za-z]{2,})");

    cout << "Найденные e-mail адреса:" << endl;
    for (sregex_iterator it(text.begin(), text.end(), emailPattern), end;
         it != end; ++it) {
        cout << it->str() << endl;
    }
}

void CircleTask() {
    cout << "Введите радиус окружности: ";
    string input;
    if (!getline(cin, input)) {
        return;
    }

    istringstream stream(input);
    double radius;
    char extra;
    if (!(stream >> radius) || (stream >> extra) ||
        !isfinite(radius) || radius < 0) {
        cout << "Некорректный радиус." << endl;
        return;
    }

    const double pi = acos(-1.0);
    const double length = 2 * pi * radius;
    if (!isfinite(length)) {
        cout << "Слишком большой радиус." << endl;
        return;
    }

    // Сначала выводим длину без округления до трех знаков.
    cout << "Длина окружности: " << setprecision(15) << length << endl;
    cout << "Длина с точностью до 3 знаков: "
         << fixed << setprecision(3) << length << endl;
    cout << defaultfloat << setprecision(6);
}

// Функция вывода вектора.
void PrintVector(const vector<float>& values) {
    for (float value : values) {
        cout << value << ' ';
    }
    cout << endl;
}

void VectorAndSettingsTask() {
    cout << "\n[4] Вектор и Map" << endl;

    vector<float> values;
    values.push_back(0.5f);
    values.push_back(1.5f);
    values.push_back(2.5f);
    values.push_back(3.5f);
    values.push_back(4.5f);

    cout << "Исходный вектор: ";
    PrintVector(values);

    // Вставляем между третьим и четвертым элементами (индекс 3).
    values.insert(values.begin() + 3, 3.0f);
    cout << "После вставки: ";
    PrintVector(values);

    values.pop_back();
    cout << "После удаления последнего элемента: ";
    PrintVector(values);

    // Первоначальная проверка через экземпляр класса.
    /*
    Settings settings;
    settings.Add("language", "Russian");
    settings.Add("theme", "light");
    cout << settings.Get("theme") << endl;
    settings.Print();
    */

    // После перехода на static объект больше не требуется.
    Settings::Add("language", "Russian");
    Settings::Add("theme", "light");
    Settings::Add("volume", "80");

    cout << "Значение theme: " << Settings::Get("theme") << endl;
    cout << "Содержимое Map:" << endl;
    Settings::Print();
}

// Цикл работы с текстовым файлом.
void FileTask() {
    cout << "\n[3] Работа с файлом" << endl;
    const string filename = "journal.txt";

    cout << "Команды: read — читать, erase — очистить, exit — выйти." << endl;
    while (true) {
        cout << "Введите строку: ";
        string line;

        if (!getline(cin, line) || line == "exit") {
            break;
        }

        if (line == "read") {
            // Если файл отсутствует, создаем пустой, не стирая существующий.
            ofstream create(filename, ios::app);
            if (!create) {
                cout << "Не удалось открыть файл." << endl;
                continue;
            }
            create.close();

            ifstream file(filename);
            if (!file) {
                cout << "Не удалось прочитать файл." << endl;
                continue;
            }

            cout << "Содержимое файла:" << endl;
            string saved;
            while (getline(file, saved)) {
                cout << saved << endl;
            }
        } else if (line == "erase") {
            ofstream file(filename, ios::trunc);
            if (file) {
                cout << "Файл очищен." << endl;
            } else {
                cout << "Не удалось очистить файл." << endl;
            }
        } else {
            ofstream file(filename, ios::app);
            if (!file) {
                cout << "Не удалось открыть файл." << endl;
                continue;
            }
            file << line << '\n';
            file.close();
            if (file) {
                cout << "Строка записана." << endl;
            } else {
                cout << "Ошибка записи." << endl;
            }
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    cout << "Лабораторная 7 | Строки и коллекции\n";

    cout << "[1] Строки" << endl;
    cout << "Введите строку: ";
    string input;
    if (!getline(cin, input)) {
        return 0;
    }
    StringTask(input);

    cout << "\n[2] Регулярные выражения" << endl;
    cout << "Введите свое имя: ";
    string name;
    if (!getline(cin, name)) {
        return 0;
    }

    if (IsValidName(name)) {
        cout << "Имя корректно." << endl;
    } else {
        cout << "Имя некорректно." << endl;
    }
    PrintEmails();

    cout << "\n[3] Длина окружности" << endl;
    CircleTask();

    // Задание 4 выполняем перед файловым циклом, чтобы exit завершал программу.
    VectorAndSettingsTask();
    FileTask();

    return 0;
}
