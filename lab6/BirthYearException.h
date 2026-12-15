#ifndef BIRTH_YEAR_EXCEPTION_H
#define BIRTH_YEAR_EXCEPTION_H

#include <exception>

// Коды ошибок, связанные с вводом года рождения.
enum class BirthYearError {
    NEGATIVE,
    TOO_OLD,
    FUTURE,
    INVALID_INPUT
};

class BirthYearException : public std::exception {
private:
    BirthYearError code;

public:
    explicit BirthYearException(BirthYearError code);
    BirthYearError GetCode() const;
    const char* what() const noexcept override;
};

#endif
