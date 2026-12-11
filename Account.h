// Account.h - учётные записи: Person -> Account -> AdminAccount / UserAccount.
#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "Person.h"

namespace salon {

enum class Role { Admin, User };
enum class AccountStatus { Pending, Approved, Rejected };

std::string toFileString(Role role);
std::string toFileString(AccountStatus status);
bool statusFromString(const std::string& text, AccountStatus& status);
std::string statusTitle(AccountStatus status);   // для вывода на экран

// Уровень 2: учётная запись. Остаётся абстрактной, т.к. role() не реализована.
class Account : public Person {
public:
    Account() : Person(""), status_(AccountStatus::Pending) {}
    Account(const std::string& login, const std::string& fullName,
            const std::string& passwordHash, AccountStatus status)
        : Person(fullName), login_(login), passwordHash_(passwordHash), status_(status) {}

    virtual Role role() const = 0;

    const std::string& login() const { return login_; }
    const std::string& passwordHash() const { return passwordHash_; }
    AccountStatus status() const { return status_; }
    void setStatus(AccountStatus status) { status_ = status; }
    void setPasswordHash(const std::string& hash) { passwordHash_ = hash; }

    bool checkPassword(const std::string& plainPassword) const;
    static std::string hashFor(const std::string& login, const std::string& plainPassword);

    // Разбор строки файла в объект нужного типа (используется шаблоном FileStorage)
    static std::shared_ptr<Account> parse(const std::string& line);

    // Дружественные операторы ввода/вывода (запись и чтение строки файла accounts.txt)
    friend std::ostream& operator<<(std::ostream& out, const Account& account);
    friend std::istream& operator>>(std::istream& in, Account& account);

private:
    std::string login_;
    std::string passwordHash_;
    AccountStatus status_;
};

// Уровень 3: администратор
class AdminAccount : public Account {
public:
    using Account::Account;
    Role role() const override { return Role::Admin; }
    std::string roleTitle() const override { return "Администратор"; }
};

// Уровень 3: пользователь (продавец-консультант)
class UserAccount : public Account {
public:
    using Account::Account;
    Role role() const override { return Role::User; }
    std::string roleTitle() const override { return "Пользователь"; }
};

// Паттерн «Фабричный метод»: создаёт объект нужного класса по роли
class AccountFactory {
public:
    static std::shared_ptr<Account> create(Role role, const std::string& login,
                                           const std::string& fullName,
                                           const std::string& passwordHash,
                                           AccountStatus status);
    static std::shared_ptr<Account> createEmpty(Role role);
};

void writeAccountTable(std::ostream& out, const std::vector<std::shared_ptr<Account>>& accounts);

} // namespace salon
