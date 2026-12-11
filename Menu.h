// Menu.h - абстрактный базовый класс всех меню.
// Паттерн «Шаблонный метод»: порядок работы (показать меню -> считать выбор -> выполнить)
// задан в run(), а конкретные шаги переопределяются в наследниках.
#pragma once

namespace salon {

class Menu {
public:
    virtual ~Menu() = default;
    void run();

protected:
    virtual void showMenu() const = 0;        // вывести пункты меню
    virtual int maxChoice() const = 0;        // максимальный номер пункта (0 - всегда «выход»)
    virtual bool handle(int choice) = 0;      // выполнить пункт; false - закрыть меню
    virtual bool pauseAfterAction() const { return true; }
};

} // namespace salon
