// AuthService.h - регистрация, авторизация и управление заявками пользователей.
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Account.h"
#include "DataStore.h"

namespace salon {

class AuthService {
public:
    explicit AuthService(DataStore& store) : store_(store) {}

    void ensureDefaultAdmin();   // создаёт admin/admin, если в системе нет администратора

    void registerRequest(const std::string& login, const std::string& fullName, const std::string& password);
    std::shared_ptr<Account> login(const std::string& login, const std::string& password) const;

    std::shared_ptr<Account> find(const std::string& login) const;
    std::vector<std::shared_ptr<Account>> pendingRequests() const;
    std::vector<std::shared_ptr<Account>> allAccounts() const { return store_.accounts().all(); }

    void approve(const std::string& login);
    void reject(const std::string& login);
    void removeUser(const std::string& login);
    void changePassword(Account& account, const std::string& oldPassword, const std::string& newPassword);

private:
    std::shared_ptr<Account> getPending(const std::string& login) const;

    DataStore& store_;
};

} // namespace salon
