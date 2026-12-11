#include "AuthService.h"

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

namespace {
const std::size_t kMinPasswordLength = 4;
}

void AuthService::ensureDefaultAdmin() {
    auto admin = store_.accounts().findIf([](const Account& a) { return a.role() == Role::Admin; });
    if (admin) return;
    store_.accounts().add(AccountFactory::create(Role::Admin, "admin", "Главный администратор",
                                                 Account::hashFor("admin", "admin"), AccountStatus::Approved));
    store_.saveAccounts();
}

std::shared_ptr<Account> AuthService::find(const std::string& login) const {
    return store_.accounts().findIf([&](const Account& a) { return a.login() == login; });
}

void AuthService::registerRequest(const std::string& login, const std::string& fullName, const std::string& password) {
    if (!utils::isValidLogin(login)) {
        throw err::ValidationError("логин: 3-20 символов, только латиница, цифры и «_»");
    }
    if (fullName.empty() || utils::hasForbiddenChars(fullName)) {
        throw err::ValidationError("некорректное ФИО");
    }
    if (password.size() < kMinPasswordLength) {
        throw err::ValidationError("пароль должен содержать не менее 4 символов");
    }

    auto existing = find(login);
    if (existing) {
        if (existing->status() != AccountStatus::Rejected) {
            throw err::DuplicateError("пользователь с таким логином уже существует или ожидает одобрения");
        }
        // Отклонённую заявку можно подать повторно - старая запись заменяется
        store_.accounts().removeIf([&](const Account& a) { return a.login() == login; });
    }
    store_.accounts().add(AccountFactory::create(Role::User, login, fullName,
                                                 Account::hashFor(login, password), AccountStatus::Pending));
    store_.saveAccounts();
}

std::shared_ptr<Account> AuthService::login(const std::string& login, const std::string& password) const {
    auto account = find(login);
    if (!account || !account->checkPassword(password)) {
        throw err::AuthError("неверный логин или пароль");
    }
    if (account->status() == AccountStatus::Pending) {
        throw err::AuthError("ваша заявка на регистрацию ещё не рассмотрена администратором");
    }
    if (account->status() == AccountStatus::Rejected) {
        throw err::AuthError("ваша заявка на регистрацию отклонена администратором");
    }
    return account;
}

std::vector<std::shared_ptr<Account>> AuthService::pendingRequests() const {
    return store_.accounts().filter([](const Account& a) { return a.status() == AccountStatus::Pending; });
}

std::shared_ptr<Account> AuthService::getPending(const std::string& login) const {
    auto account = find(login);
    if (!account) throw err::NotFoundError("пользователь «" + login + "» не найден");
    if (account->status() != AccountStatus::Pending) {
        throw err::ValidationError("заявка пользователя «" + login + "» уже обработана");
    }
    return account;
}

void AuthService::approve(const std::string& login) {
    getPending(login)->setStatus(AccountStatus::Approved);
    store_.saveAccounts();
}

void AuthService::reject(const std::string& login) {
    getPending(login)->setStatus(AccountStatus::Rejected);
    store_.saveAccounts();
}

void AuthService::removeUser(const std::string& login) {
    auto account = find(login);
    if (!account) throw err::NotFoundError("пользователь «" + login + "» не найден");
    if (account->role() == Role::Admin) throw err::ValidationError("администратора удалить нельзя");
    store_.accounts().removeIf([&](const Account& a) { return a.login() == login; });
    store_.saveAccounts();
}

void AuthService::changePassword(Account& account, const std::string& oldPassword, const std::string& newPassword) {
    if (!account.checkPassword(oldPassword)) throw err::AuthError("текущий пароль введён неверно");
    if (newPassword.size() < kMinPasswordLength) {
        throw err::ValidationError("пароль должен содержать не менее 4 символов");
    }
    account.setPasswordHash(Account::hashFor(account.login(), newPassword));
    store_.saveAccounts();
}

} // namespace salon
