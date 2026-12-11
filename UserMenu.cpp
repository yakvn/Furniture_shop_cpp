#include "UserMenu.h"

#include <iostream>

#include "Dialogs.h"
#include "Session.h"
#include "Utils.h"

namespace salon {

void UserMenu::showMenu() const {
    utils::printTitle("МЕНЮ ПОЛЬЗОВАТЕЛЯ");
    std::cout << "Вы вошли как: " << Session::instance().current()->fullName() << "\n\n"
              << "1. Каталог (просмотр, поиск, фильтры, сортировка)\n"
              << "2. Оформить продажу\n"
              << "3. Мои продажи\n"
              << "4. Отчёт о моей прибыли\n"
              << "5. Сменить пароль\n"
              << "0. Выйти из аккаунта\n";
}

bool UserMenu::handle(int choice) {
    switch (choice) {
        case 1: ui::browseProducts(products_); break;
        case 2: makeSale(); break;
        case 3: showMySales(); break;
        case 4:
            utils::printTitle("ОТЧЁТ О МОЕЙ ПРИБЫЛИ");
            ui::runReportDialog(sales_, Session::instance().current()->login());
            break;
        case 5: ui::changePasswordDialog(auth_, *Session::instance().current()); break;
        default: return false;
    }
    return true;
}

void UserMenu::makeSale() {
    utils::printTitle("ОФОРМЛЕНИЕ ПРОДАЖИ");
    writeProductTable(std::cout, products_.inStock());

    int id = utils::readNumber<int>("\nID товара: ", 1, 1000000);
    auto product = products_.getById(id);
    if (product->quantity() == 0) throw err::StockError("товара нет в наличии");

    int quantity = utils::readNumber<int>("Количество (доступно " + std::to_string(product->quantity()) + "): ",
                                          1, product->quantity());
    int discount = utils::readNumber<int>("Скидка, % (0-50): ", 0, 50);
    std::string customer = utils::readText("Покупатель (Enter - пропустить): ", 40, true);

    if (!utils::askYesNo("Оформить заказ?")) {
        std::cout << "Оформление отменено.\n";
        return;
    }
    auto sale = sales_.sell(id, quantity, discount, Session::instance().current()->login(), customer);
    writeReceipt(std::cout, *sale);
}

void UserMenu::showMySales() {
    utils::printTitle("МОИ ПРОДАЖИ");
    writeSaleTable(std::cout, sales_.bySeller(Session::instance().current()->login()));
}

} // namespace salon
