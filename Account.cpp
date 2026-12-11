#include "Account.h"

#include <iostream>
#include <sstream>

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

std::string toFileString(Role role) { return role == Role::Admin ? "admin" : "user"; }

std::string toFileString(AccountStatus status) {
    switch (status) {
        case AccountStatus::Pending:  return "pending";
        case AccountStatus::Approved: return "approved";
        default:                      return "rejected";
    }
}

bool statusFromString(const std::string& text, AccountStatus& status) {
    if (text == "pending")  { status = AccountStatus::Pending;  return true; }
    if (text == "approved") { status = AccountStatus::Approved; return true; }
    if (text == "rejected") { status = AccountStatus::Rejected; return true; }
    return false;
}

std::string statusTitle(AccountStatus status) {
    switch (status) {
        case AccountStatus::Pending:  return "Ожидает";
        case AccountStatus::Approved: return "Одобрена";
        default:                      return "Отклонена";
    }
}

std::string Account::hashFor(const std::string& login, const std::string& plainPassword) {
    return utils::hashPassword(plainPassword, login);   // логин используется как «соль»
}

bool Account::checkPassword(const std::string& plainPassword) const {
    return passwordHash_ == hashFor(login_, plainPassword);
}

std::shared_ptr<Account> Account::parse(const std::string& line) {
    std::vector<std::string> fields = utils::split(line, ';');
    if (fields.size() != 5) {
        throw err::ValidationError("в записи аккаунта должно быть 5 полей, найдено " +
                                   std::to_string(fields.size()));
    }
    Role role;
    if (fields[3] == "admin")     role = Role::Admin;
    else if (fields[3] == "user") role = Role::User;
    else throw err::ValidationError("неизвестная роль «" + fields[3] + "»");

    std::shared_ptr<Account> account = AccountFactory::createEmpty(role);
    std::istringstream stream(line);
    if (!(stream >> *account)) {
        throw err::ValidationError("некорректная запись аккаунта");
    }
    return account;
}

// Формат строки: логин;ФИО;хеш_пароля;роль;статус
std::ostream& operator<<(std::ostream& out, const Account& account) {
    out << account.login_ << ';' << account.fullName() << ';' << account.passwordHash_ << ';'
        << toFileString(account.role()) << ';' << toFileString(account.status_) << '\n';
    return out;
}

std::istream& operator>>(std::istream& in, Account& account) {
    std::string line;
    if (!std::getline(in, line)) return in;
    std::vector<std::string> f = utils::split(line, ';');
    AccountStatus status;
    if (f.size() != 5 || f[0].empty() || !statusFromString(f[4], status)) {
        in.setstate(std::ios::failbit);   // сообщаем вызывающему коду об ошибке формата
        return in;
    }
    account.login_ = f[0];
    account.setFullName(f[1]);
    account.passwordHash_ = f[2];
    account.status_ = status;
    return in;
}

std::shared_ptr<Account> AccountFactory::createEmpty(Role role) {
    if (role == Role::Admin) return std::make_shared<AdminAccount>();
    return std::make_shared<UserAccount>();
}

std::shared_ptr<Account> AccountFactory::create(Role role, const std::string& login,
                                                const std::string& fullName,
                                                const std::string& passwordHash,
                                                AccountStatus status) {
    if (role == Role::Admin) return std::make_shared<AdminAccount>(login, fullName, passwordHash, status);
    return std::make_shared<UserAccount>(login, fullName, passwordHash, status);
}

void writeAccountTable(std::ostream& out, const std::vector<std::shared_ptr<Account>>& accounts) {
    if (accounts.empty()) {
        out << "Список пуст.\n";
        return;
    }
    out << utils::padRight("Логин", 20) << " " << utils::padRight("ФИО", 28) << " "
        << utils::padRight("Роль", 14) << " " << "Статус\n";
    out << std::string(76, '-') << "\n";
    for (const auto& a : accounts) {
        out << utils::padRight(a->login(), 20) << " " << utils::padRight(a->fullName(), 28) << " "
            << utils::padRight(a->roleTitle(), 14) << " " << statusTitle(a->status()) << "\n";
    }
}

} // namespace salon
