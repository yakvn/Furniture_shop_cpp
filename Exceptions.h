// Exceptions.h - собственные классы исключений программы.
// Иерархия: std::runtime_error -> SalonError -> ValidationError -> DuplicateError / StockError
#pragma once
#include <stdexcept>
#include <string>

namespace salon {
namespace err {

// Базовое исключение приложения (уровень 2 после std::runtime_error)
class SalonError : public std::runtime_error {
public:
    explicit SalonError(const std::string& message) : std::runtime_error(message) {}
};

// Некорректные данные (пустое поле, отрицательная цена и т.п.)
class ValidationError : public SalonError {
public:
    explicit ValidationError(const std::string& message) : SalonError(message) {}
};

// Попытка создать уже существующую запись
class DuplicateError : public ValidationError {
public:
    explicit DuplicateError(const std::string& message) : ValidationError(message) {}
};

// Недостаточно товара на складе
class StockError : public ValidationError {
public:
    explicit StockError(const std::string& message) : ValidationError(message) {}
};

// Ошибка авторизации (неверный пароль, заявка не одобрена)
class AuthError : public SalonError {
public:
    explicit AuthError(const std::string& message) : SalonError(message) {}
};

// Запись не найдена
class NotFoundError : public SalonError {
public:
    explicit NotFoundError(const std::string& message) : SalonError(message) {}
};

// Ошибка работы с файлами
class FileError : public SalonError {
public:
    explicit FileError(const std::string& message) : SalonError(message) {}
};

// Поток ввода закрыт (Ctrl+D / Ctrl+Z) - программу нужно завершить
class InputClosedError : public SalonError {
public:
    explicit InputClosedError(const std::string& message) : SalonError(message) {}
};

} // namespace err
} // namespace salon
