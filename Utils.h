// Utils.h - вспомогательные функции: строки, ввод с контролем ошибок, хеш пароля.
#pragma once
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Exceptions.h"

namespace salon {
namespace utils {

// ---------- Работа со строками ----------
std::string trim(const std::string& s);
std::vector<std::string> split(const std::string& s, char delimiter);
std::string toLower(const std::string& s);                 // понимает латиницу и кириллицу (UTF-8)
bool containsIgnoreCase(const std::string& text, const std::string& part);
std::size_t utf8Length(const std::string& s);              // длина в символах, а не в байтах
std::string padRight(const std::string& s, std::size_t width);
std::string padLeft(const std::string& s, std::size_t width);
std::string fixed(double value, int digits);              // число с заданным количеством знаков
std::string money(double value);                          // 2 знака после запятой

// ---------- Пароли, даты, проверки ----------
std::string hashPassword(const std::string& password, const std::string& salt);
std::string currentDate();                                // ГГГГ-ММ-ДД
bool isValidDate(const std::string& s);
bool isValidLogin(const std::string& s);
bool toInt(const std::string& s, int& out);
bool toDouble(const std::string& s, double& out);

// Встроенная (inline) функция: запрещённые символы в текстовых полях файла
inline bool hasForbiddenChars(const std::string& s) {
    return s.find(';') != std::string::npos || s.find('\n') != std::string::npos;
}

// ---------- Ввод / вывод ----------
std::string readLine(const std::string& prompt);
std::string readText(const std::string& prompt, std::size_t maxLength = 50, bool allowEmpty = false);
std::string readDate(const std::string& prompt, const std::string& defaultValue);
bool askYesNo(const std::string& prompt);
void waitEnter();
void printTitle(const std::string& title);

inline void printLine(std::size_t width = 60, char symbol = '-') {
    std::cout << std::string(width, symbol) << "\n";
}

// Шаблон функции: безопасное чтение числа любого типа (int, double, ...) в диапазоне [minValue; maxValue]
template <typename T>
T readNumber(const std::string& prompt, T minValue, T maxValue) {
    while (true) {
        std::string line = readLine(prompt);
        std::replace(line.begin(), line.end(), ',', '.');   // разрешаем запятую в дробных числах
        std::istringstream stream(line);
        T value{};
        if ((stream >> value) && (stream >> std::ws).eof() && value >= minValue && value <= maxValue) {
            return value;
        }
        std::ostringstream range;
        range.precision(10);
        range << "[" << minValue << "; " << maxValue << "]";
        std::cout << "Ошибка: нужно ввести число в диапазоне " << range.str() << ".\n";
    }
}

} // namespace utils
} // namespace salon
