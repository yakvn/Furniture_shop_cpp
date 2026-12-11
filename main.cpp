// main.cpp - точка входа: загрузка данных и запуск стартового меню.
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

#include "AuthMenu.h"
#include "AuthService.h"
#include "DataStore.h"
#include "Exceptions.h"
#include "ProductService.h"
#include "SaleService.h"

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);          // русский язык в консоли Windows
    SetConsoleOutputCP(CP_UTF8);
#endif

    try {
        salon::DataStore store;
        store.loadAll();                 // чтение файлов accounts.txt, products.txt, sales.txt

        salon::AuthService auth(store);
        salon::ProductService products(store);
        salon::SaleService sales(store);
        auth.ensureDefaultAdmin();       // при первом запуске создаётся admin / admin

        salon::AuthMenu menu(auth, products, sales);
        menu.run();
        std::cout << "\nДо свидания!\n";
    } catch (const salon::err::InputClosedError&) {
        std::cout << "\nВвод завершён. Работа программы остановлена.\n";
    } catch (const salon::err::FileError& error) {
        std::cerr << "\nОшибка работы с файлами: " << error.what() << "\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "\nНепредвиденная ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
