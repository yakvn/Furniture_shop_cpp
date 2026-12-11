#include "Dialogs.h"

#include <fstream>
#include <iostream>

#include "Exceptions.h"
#include "Utils.h"

namespace salon {
namespace ui {

std::string chooseCategory() {
    const auto& list = ProductService::categories();
    for (std::size_t i = 0; i < list.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << list[i] << "\n";
    }
    int number = utils::readNumber<int>("Номер категории: ", 1, static_cast<int>(list.size()));
    return list[number - 1];
}

void browseProducts(ProductService& products) {
    auto current = products.all();   // список, который сейчас показан на экране
    while (true) {
        utils::printTitle("КАТАЛОГ ТОВАРОВ");
        writeProductTable(std::cout, current);
        std::cout << "Показано позиций: " << current.size() << "\n\n";
        std::cout << "1. Поиск по названию\n"
                  << "2. Фильтр по диапазону цены\n"
                  << "3. Фильтр по категории\n"
                  << "4. Только товары в наличии\n"
                  << "5. Сортировка текущего списка\n"
                  << "6. Показать весь каталог\n"
                  << "0. Назад\n";
        int choice = utils::readNumber<int>("Ваш выбор: ", 0, 6);
        switch (choice) {
            case 0:
                return;
            case 1:
                current = products.search(utils::readText("Часть названия: "));
                break;
            case 2: {
                double low = utils::readNumber<double>("Цена от: ", 0.0, 1000000.0);
                double high = utils::readNumber<double>("Цена до: ", low, 1000000.0);
                current = products.search(low, high);
                break;
            }
            case 3:
                current = products.byCategory(chooseCategory());
                break;
            case 4:
                current = products.inStock();
                break;
            case 5: {
                std::cout << "1. По названию\n2. По цене\n3. По остатку\n4. По прибыли с единицы\n";
                int field = utils::readNumber<int>("Сортировать по: ", 1, 4);
                bool ascending = utils::readNumber<int>("1 - по возрастанию, 2 - по убыванию: ", 1, 2) == 1;
                ProductSort key = ProductSort::ByName;
                if (field == 2) key = ProductSort::ByPrice;
                else if (field == 3) key = ProductSort::ByQuantity;
                else if (field == 4) key = ProductSort::ByMargin;
                current = products.sorted(current, key, ascending);
                break;
            }
            default:
                current = products.all();
                break;
        }
    }
}

void runReportDialog(SaleService& sales, const std::string& seller) {
    std::string from = utils::readDate("Начало периода ГГГГ-ММ-ДД (Enter - с начала): ", "0000-00-00");
    std::string to = utils::readDate("Конец периода ГГГГ-ММ-ДД (Enter - по сегодня): ", "9999-99-99");
    if (from > to) throw err::ValidationError("начало периода позже его конца");

    Report report = sales.makeReport(from, to, seller);
    std::cout << report;

    if (utils::askYesNo("Сохранить отчёт в текстовый файл?")) {
        std::string fileName = "report_" + utils::currentDate() + ".txt";
        std::ofstream file(fileName, std::ios::trunc);
        if (!file) throw err::FileError("не удалось создать файл " + fileName);
        file << report;
        file.flush();
        if (!file) throw err::FileError("ошибка записи в файл " + fileName);
        std::cout << "Отчёт сохранён в файл " << fileName << "\n";
    }
}

void changePasswordDialog(AuthService& auth, Account& account) {
    std::string oldPassword = utils::readLine("Текущий пароль: ");
    std::string newPassword = utils::readLine("Новый пароль (не менее 4 символов): ");
    std::string repeat = utils::readLine("Повторите новый пароль: ");
    if (newPassword != repeat) throw err::ValidationError("пароли не совпадают");
    auth.changePassword(account, oldPassword, newPassword);
    std::cout << "Пароль успешно изменён.\n";
}

} // namespace ui
} // namespace salon
