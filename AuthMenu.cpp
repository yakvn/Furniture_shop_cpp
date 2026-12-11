#include "AuthMenu.h"

#include <iostream>
#include <memory>

#include "AdminMenu.h"
#include "Session.h"
#include "UserMenu.h"
#include "Utils.h"

namespace salon {

void AuthMenu::showMenu() const {
    utils::printTitle("УЧЁТ ПРИБЫЛИ ОТ ПРОДАЖ В МЕБЕЛЬНОМ САЛОНЕ");
    std::cout << "1. Войти\n"
              << "2. Зарегистрироваться (заявка администратору)\n"
              << "0. Выход из программы\n";
}

bool AuthMenu::handle(int choice) {
    switch (choice) {
        case 1: loginUser(); break;
        case 2: registerUser(); break;
        default: return false;
    }
    return true;
}

void AuthMenu::loginUser() {
    utils::printTitle("ВХОД В СИСТЕМУ");
    std::string login = utils::readLine("Логин: ");
    std::string password = utils::readLine("Пароль: ");

    std::shared_ptr<Account> account = auth_.login(login, password);   // бросает AuthError при ошибке
    Session::instance().login(account);

    // Полиморфизм: тип меню выбирается по роли, дальше работаем через указатель на базовый класс Menu
    std::unique_ptr<Menu> menu;
    if (account->role() == Role::Admin) {
        menu = std::make_unique<AdminMenu>(auth_, products_, sales_);
    } else {
        menu = std::make_unique<UserMenu>(auth_, products_, sales_);
    }
    menu->run();

    Session::instance().logout();
}

void AuthMenu::registerUser() {
    utils::printTitle("РЕГИСТРАЦИЯ");
    std::string fullName = utils::readText("ФИО: ", 28);

    std::string login;
    while (true) {
        login = utils::readLine("Логин (3-20 символов: латиница, цифры, «_»): ");
        if (utils::isValidLogin(login)) break;
        std::cout << "Ошибка: недопустимый логин.\n";
    }

    std::string password = utils::readLine("Пароль (не менее 4 символов): ");
    std::string repeat = utils::readLine("Повторите пароль: ");
    if (password != repeat) throw err::ValidationError("пароли не совпадают");

    auth_.registerRequest(login, fullName, password);
    std::cout << "\nЗаявка отправлена. Войти можно после одобрения администратором.\n";
}

} // namespace salon
