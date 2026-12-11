// AdminMenu.h - меню администратора.
#pragma once
#include "AuthService.h"
#include "Menu.h"
#include "ProductService.h"
#include "SaleService.h"

namespace salon {

class AdminMenu : public Menu {
public:
    AdminMenu(AuthService& auth, ProductService& products, SaleService& sales)
        : auth_(auth), products_(products), sales_(sales) {}

protected:
    void showMenu() const override;
    int maxChoice() const override { return 11; }
    bool handle(int choice) override;

private:
    void processRequests();   // заявки на регистрацию
    void showUsers();
    void removeUser();
    void addProduct();
    void editProduct();
    void removeProduct();
    void cancelSale();
    void showReport();

    AuthService& auth_;
    ProductService& products_;
    SaleService& sales_;
};

} // namespace salon
