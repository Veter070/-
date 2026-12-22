#include "Settings.h"
#include <iostream>

// Статическое поле принадлежит классу, а не отдельному объекту.
std::map<std::string, std::string> Settings::settings;

void Settings::Add(const std::string& key, const std::string& value) {
    settings[key] = value;
}

std::string Settings::Get(const std::string& key) {
    auto it = settings.find(key);
    if (it != settings.end()) {
        return it->second;
    }
    return ""; // Если ключ отсутствует, возвращаем пустую строку.
}

void Settings::Print() {
    for (const auto& pair : settings) {
        std::cout << pair.first << " = " << pair.second << std::endl;
    }
}
