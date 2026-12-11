// Session.h - паттерн «Одиночка» (Singleton): единственный объект с текущим пользователем.
#pragma once
#include <memory>

#include "Account.h"

namespace salon {

class Session {
public:
    static Session& instance() {
        static Session session;   // создаётся один раз при первом обращении
        return session;
    }

    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    void login(std::shared_ptr<Account> account) { current_ = std::move(account); }
    void logout() { current_.reset(); }
    std::shared_ptr<Account> current() const { return current_; }
    bool isLoggedIn() const { return current_ != nullptr; }

private:
    Session() = default;
    std::shared_ptr<Account> current_;
};

} // namespace salon
