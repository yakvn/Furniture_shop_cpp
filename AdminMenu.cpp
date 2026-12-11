#include "AdminMenu.h"

#include <iostream>

#include "Dialogs.h"
#include "Exceptions.h"
#include "Session.h"
#include "Utils.h"

namespace salon {

void AdminMenu::showMenu() const {
    utils::printTitle("МЕНЮ АДМИНИСТРАТОРА");
    std::cout << "Вы вошли как: " << Session::instance().current()->fullName() << "\n\n"
              << "-- Пользователи --\n"
              << " 1. Заявки на регистрацию (одобрить / отклонить)\n"
              << " 2. Список пользователей\n"
              << " 3. Удалить пользователя\n"
              << "-- Товары --\n"
              << " 4. Каталог (просмотр, поиск, фильтры, сортировка)\n"
              << " 5. Добавить товар\n"
              << " 6. Редактировать товар\n"
              << " 7. Удалить товар\n"
              << "-- Продажи --\n"
              << " 8. Журнал всех продаж\n"
              << " 9. Отменить продажу\n"
              << "10. Отчёт о прибыли\n"
              << "-- Прочее --\n"
              << "11. Сменить пароль\n"
              << " 0. Выйти из аккаунта\n";
}

bool AdminMenu::handle(int choice) {
    switch (choice) {
        case 1:  processRequests(); break;
        case 2:  showUsers(); break;
        case 3:  removeUser(); break;
        case 4:  ui::browseProducts(products_); break;
        case 5:  addProduct(); break;
        case 6:  editProduct(); break;
        case 7:  removeProduct(); break;
        case 8:
            utils::printTitle("ЖУРНАЛ ПРОДАЖ");
            writeSaleTable(std::cout, sales_.all());
            break;
        case 9:  cancelSale(); break;
        case 10: showReport(); break;
        case 11: ui::changePasswordDialog(auth_, *Session::instance().current()); break;
        default: return false;
    }
    return true;
}

void AdminMenu::processRequests() {
    while (true) {
        auto pending = auth_.pendingRequests();
        utils::printTitle("ЗАЯВКИ НА РЕГИСТРАЦИЮ");
        if (pending.empty()) {
            std::cout << "Новых заявок нет.\n";
            return;
        }
        writeAccountTable(std::cout, pending);
        std::string login = utils::readLine("\nЛогин для обработки (Enter - назад): ");
        if (login.empty()) return;

        std::cout << "1. Одобрить\n2. Отклонить\n0. Отмена\n";
        int choice = utils::readNumber<int>("Ваш выбор: ", 0, 2);
        if (choice == 1) {
            auth_.approve(login);
            std::cout << "Заявка пользователя «" << login << "» одобрена.\n";
        } else if (choice == 2) {
            auth_.reject(login);
            std::cout << "Заявка пользователя «" << login << "» отклонена.\n";
        }
    }
}

void AdminMenu::showUsers() {
    utils::printTitle("ПОЛЬЗОВАТЕЛИ СИСТЕМЫ");
    writeAccountTable(std::cout, auth_.allAccounts());
}

void AdminMenu::removeUser() {
    showUsers();
    std::string login = utils::readLine("\nЛогин пользователя для удаления (Enter - отмена): ");
    if (login.empty()) return;
    if (!utils::askYesNo("Удалить пользователя «" + login + "»?")) return;
    auth_.removeUser(login);
    std::cout << "Пользователь удалён.\n";
}

void AdminMenu::addProduct() {
    utils::printTitle("ДОБАВЛЕНИЕ ТОВАРА");
    std::string name = utils::readText("Название (до 30 символов): ", 30);
    std::string category = ui::chooseCategory();
    double buy = utils::readNumber<double>("Закупочная цена, BYN: ", 0.01, 1000000.0);
    double sell = utils::readNumber<double>("Цена продажи, BYN: ", 0.01, 1000000.0);
    if (sell < buy) std::cout << "Внимание: цена продажи ниже закупочной - товар будет продаваться в убыток.\n";
    int quantity = utils::readNumber<int>("Количество на складе: ", 0, 100000);

    auto product = products_.add(name, category, buy, sell, quantity);
    std::cout << "Товар добавлен, ID = " << product->id() << ".\n";
}

void AdminMenu::editProduct() {
    writeProductTable(std::cout, products_.all());
    int id = utils::readNumber<int>("\nID товара для редактирования: ", 1, 1000000);
    auto product = products_.getById(id);

    while (true) {
        utils::printTitle("РЕДАКТИРОВАНИЕ ТОВАРА");
        writeProductTable(std::cout, {product});
        std::cout << "\n1. Название\n2. Категория\n3. Закупочная цена\n4. Цена продажи\n"
                  << "5. Остаток на складе\n0. Готово\n";
        int field = utils::readNumber<int>("Что изменить: ", 0, 5);
        if (field == 0) return;
        switch (field) {
            case 1: product->setName(utils::readText("Новое название: ", 30)); break;
            case 2: product->setCategory(ui::chooseCategory()); break;
            case 3: product->setPurchasePrice(utils::readNumber<double>("Новая закупочная цена: ", 0.01, 1000000.0)); break;
            case 4: product->setSalePrice(utils::readNumber<double>("Новая цена продажи: ", 0.01, 1000000.0)); break;
            default: product->setQuantity(utils::readNumber<int>("Новый остаток: ", 0, 100000)); break;
        }
        products_.save();
        std::cout << "Изменения сохранены.\n";
    }
}

void AdminMenu::removeProduct() {
    writeProductTable(std::cout, products_.all());
    int id = utils::readNumber<int>("\nID товара для удаления: ", 1, 1000000);
    auto product = products_.getById(id);
    if (!utils::askYesNo("Удалить товар «" + product->name() + "»?")) return;
    products_.remove(id);
    std::cout << "Товар удалён.\n";
}

void AdminMenu::cancelSale() {
    utils::printTitle("ОТМЕНА ПРОДАЖИ");
    writeSaleTable(std::cout, sales_.all());
    int id = utils::readNumber<int>("\nID продажи для отмены: ", 1, 1000000);
    if (!utils::askYesNo("Отменить продажу №" + std::to_string(id) + " (товар вернётся на склад)?")) return;
    sales_.cancel(id);
    std::cout << "Продажа отменена.\n";
}

void AdminMenu::showReport() {
    utils::printTitle("ОТЧЁТ О ПРИБЫЛИ");
    std::string seller = utils::readLine("Логин продавца (Enter - все продавцы): ");
    if (!seller.empty() && !auth_.find(seller)) {
        throw err::NotFoundError("пользователь «" + seller + "» не найден");
    }
    ui::runReportDialog(sales_, seller);
}

} // namespace salon
