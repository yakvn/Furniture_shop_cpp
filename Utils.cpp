#define _CRT_SECURE_NO_WARNINGS
#include "Utils.h"

#include <cctype>
#include <cmath>
#include <ctime>
#include <iomanip>

namespace salon {
namespace utils {

std::string trim(const std::string& s) {
    const char* spaces = " \t\r\n";
    std::size_t first = s.find_first_not_of(spaces);
    if (first == std::string::npos) return "";
    std::size_t last = s.find_last_not_of(spaces);
    return s.substr(first, last - first + 1);
}

// Разбиение строки по разделителю. Пустые поля (в том числе последнее) сохраняются.
std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> parts;
    std::string current;
    for (char c : s) {
        if (c == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    parts.push_back(current);
    return parts;
}

// Приведение к нижнему регистру. Кириллица в UTF-8 занимает 2 байта:
// А-П = D0 90..9F -> D0 B0..BF, Р-Я = D0 A0..AF -> D1 80..8F, Ё = D0 81 -> D1 91.
std::string toLower(const std::string& s) {
    std::string result;
    result.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            result += static_cast<char>(std::tolower(c));
        } else if (c == 0xD0 && i + 1 < s.size()) {
            unsigned char d = static_cast<unsigned char>(s[i + 1]);
            if (d >= 0x90 && d <= 0x9F) {
                result += static_cast<char>(0xD0);
                result += static_cast<char>(d + 0x20);
            } else if (d >= 0xA0 && d <= 0xAF) {
                result += static_cast<char>(0xD1);
                result += static_cast<char>(d - 0x20);
            } else if (d == 0x81) {
                result += static_cast<char>(0xD1);
                result += static_cast<char>(0x91);
            } else {
                result += static_cast<char>(c);
                result += static_cast<char>(d);
            }
            ++i;
        } else {
            result += static_cast<char>(c);
        }
    }
    return result;
}

bool containsIgnoreCase(const std::string& text, const std::string& part) {
    return toLower(text).find(toLower(part)) != std::string::npos;
}

std::size_t utf8Length(const std::string& s) {
    std::size_t count = 0;
    for (char c : s) {
        if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) ++count;
    }
    return count;
}

// Обрезка строки до n символов (не байтов)
static std::string cutUtf8(const std::string& s, std::size_t n) {
    std::size_t count = 0, i = 0;
    while (i < s.size()) {
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) {
            if (count == n) break;
            ++count;
        }
        ++i;
    }
    return s.substr(0, i);
}

std::string padRight(const std::string& s, std::size_t width) {
    std::string cut = cutUtf8(s, width);
    return cut + std::string(width - utf8Length(cut), ' ');
}

std::string padLeft(const std::string& s, std::size_t width) {
    std::string cut = cutUtf8(s, width);
    return std::string(width - utf8Length(cut), ' ') + cut;
}

std::string fixed(double value, int digits) {
    if (std::fabs(value) < 0.5 * std::pow(10.0, -digits)) value = 0;   // чтобы не получить "-0.00"
    std::ostringstream out;
    out << std::fixed << std::setprecision(digits) << value;
    return out.str();
}

std::string money(double value) { return fixed(value, 2); }

// Учебный односторонний хеш пароля (FNV-1a, 64 бита, 1000 раундов, соль = логин).
// В файле хранится только хеш, восстановить по нему пароль нельзя.
std::string hashPassword(const std::string& password, const std::string& salt) {
    unsigned long long hash = 1469598103934665603ULL;
    const std::string data = salt + ":" + password;
    for (int round = 0; round < 1000; ++round) {
        for (unsigned char c : data) {
            hash ^= c;
            hash *= 1099511628211ULL;
        }
    }
    std::ostringstream out;
    out << std::hex << std::setw(16) << std::setfill('0') << hash;
    return out.str();
}

std::string currentDate() {
    std::time_t now = std::time(nullptr);
    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", std::localtime(&now));
    return buffer;
}

bool isValidDate(const std::string& s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    int month = std::stoi(s.substr(5, 2));
    int day = std::stoi(s.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

bool isValidLogin(const std::string& s) {
    if (s.size() < 3 || s.size() > 20) return false;
    for (char c : s) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_') return false;
    }
    return true;
}

bool toInt(const std::string& s, int& out) {
    std::istringstream stream(s);
    int value = 0;
    if ((stream >> value) && (stream >> std::ws).eof()) {
        out = value;
        return true;
    }
    return false;
}

bool toDouble(const std::string& s, double& out) {
    std::istringstream stream(s);
    double value = 0;
    if ((stream >> value) && (stream >> std::ws).eof()) {
        out = value;
        return true;
    }
    return false;
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw err::InputClosedError("Ввод данных завершён");
    }
    return trim(line);
}

std::string readText(const std::string& prompt, std::size_t maxLength, bool allowEmpty) {
    while (true) {
        std::string text = readLine(prompt);
        if (text.empty() && !allowEmpty) {
            std::cout << "Ошибка: поле не может быть пустым.\n";
        } else if (hasForbiddenChars(text)) {
            std::cout << "Ошибка: нельзя использовать символ «;».\n";
        } else if (utf8Length(text) > maxLength) {
            std::cout << "Ошибка: максимальная длина - " << maxLength << " символов.\n";
        } else {
            return text;
        }
    }
}

std::string readDate(const std::string& prompt, const std::string& defaultValue) {
    while (true) {
        std::string text = readLine(prompt);
        if (text.empty()) return defaultValue;
        if (isValidDate(text)) return text;
        std::cout << "Ошибка: дата должна быть в формате ГГГГ-ММ-ДД (например, 2026-11-30).\n";
    }
}

bool askYesNo(const std::string& prompt) {
    while (true) {
        std::string answer = toLower(readLine(prompt + " (д/н): "));
        if (answer == "д" || answer == "да" || answer == "y" || answer == "yes") return true;
        if (answer == "н" || answer == "нет" || answer == "n" || answer == "no") return false;
        std::cout << "Ответьте «д» или «н».\n";
    }
}

void waitEnter() {
    readLine("\nНажмите Enter, чтобы продолжить...");
}

void printTitle(const std::string& title) {
    std::cout << "\n";
    printLine(60, '=');
    std::cout << "  " << title << "\n";
    printLine(60, '=');
}

} // namespace utils
} // namespace salon
