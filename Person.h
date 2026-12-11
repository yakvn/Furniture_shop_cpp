// Person.h - абстрактный базовый класс для всех участников системы (уровень 1 иерархии).
// Иерархия: Person -> Account -> AdminAccount / UserAccount
#pragma once
#include <string>
#include <utility>

namespace salon {

class Person {
public:
    explicit Person(std::string fullName) : fullName_(std::move(fullName)) {}
    virtual ~Person() = default;

    // Чисто виртуальная функция: делает класс абстрактным
    virtual std::string roleTitle() const = 0;

    const std::string& fullName() const { return fullName_; }
    void setFullName(const std::string& name) { fullName_ = name; }

private:
    std::string fullName_;
};

} // namespace salon
