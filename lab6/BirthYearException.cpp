#include "BirthYearException.h"

BirthYearException::BirthYearException(BirthYearError code) : code(code) {
}

BirthYearError BirthYearException::GetCode() const {
    return code;
}

const char* BirthYearException::what() const noexcept {
    switch (code) {
        case BirthYearError::NEGATIVE:
            return "Вы ввели отрицательное число!";
        case BirthYearError::TOO_OLD:
            return "Что-то не верится...";
        case BirthYearError::FUTURE:
            return "Вы ещё не родились";
        case BirthYearError::INVALID_INPUT:
            return "Некорректное значение";
    }
    return "Неизвестная ошибка";
}
