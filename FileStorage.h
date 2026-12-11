// FileStorage.h - шаблон класса для хранения объектов типа T в текстовом файле (одна строка = один объект).
// Для типа T требуются: static shared_ptr<T> T::parse(const string&) и оператор вывода <<.
#pragma once
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

template <typename T>
class FileStorage {
public:
    explicit FileStorage(std::string path) : path_(std::move(path)) {}

    bool exists() const {
        std::ifstream file(path_);
        return file.good();
    }

    std::vector<std::shared_ptr<T>> load() const {
        std::vector<std::shared_ptr<T>> result;
        std::ifstream file(path_);
        if (!file) return result;   // файла нет (первый запуск) - начинаем с пустого списка

        std::string line;
        int lineNumber = 0;
        while (std::getline(file, line)) {
            ++lineNumber;
            line = utils::trim(line);
            if (line.empty()) continue;
            try {
                result.push_back(T::parse(line));
            } catch (const err::ValidationError& e) {
                throw err::FileError("Файл «" + path_ + "», строка " + std::to_string(lineNumber) + ": " + e.what());
            }
        }
        if (file.bad()) throw err::FileError("Ошибка чтения файла «" + path_ + "»");
        return result;
    }

    void save(const std::vector<std::shared_ptr<T>>& items) const {
        std::ofstream file(path_, std::ios::trunc);
        if (!file) throw err::FileError("Не удалось открыть файл «" + path_ + "» для записи");
        for (const auto& item : items) {
            file << *item;
        }
        file.flush();
        if (!file) throw err::FileError("Ошибка записи в файл «" + path_ + "»");
    }

private:
    std::string path_;
};

} // namespace salon
