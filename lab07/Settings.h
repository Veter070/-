#ifndef SETTINGS_H
#define SETTINGS_H

#include <map>
#include <string>

class Settings {
private:
    static std::map<std::string, std::string> settings;

public:
    static void Add(const std::string& key, const std::string& value);
    static std::string Get(const std::string& key);
    static void Print();
};

#endif
