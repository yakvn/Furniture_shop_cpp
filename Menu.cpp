#include "Menu.h"

#include <iostream>

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

void Menu::run() {
    bool running = true;
    while (running) {
        showMenu();
        int choice = utils::readNumber<int>("Ваш выбор: ", 0, maxChoice());
        try {
            running = handle(choice);
        } catch (const err::InputClosedError&) {
            throw;   // ввод закрыт - выходим из программы
        } catch (const err::SalonError& error) {
            std::cout << "\nОшибка: " << error.what() << "\n";   // остальные ошибки показываем и продолжаем
        }
        if (running && pauseAfterAction()) utils::waitEnter();
    }
}

} // namespace salon
