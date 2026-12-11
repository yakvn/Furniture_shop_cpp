// UserMenu.h - меню пользователя (продавца).
#pragma once
#include "AuthService.h"
#include "Menu.h"
#include "ProductService.h"
#include "SaleService.h"

namespace salon {

class UserMenu : public Menu {
public:
    UserMenu(AuthService& auth, ProductService& products, SaleService& sales)
        : auth_(auth), products_(products), sales_(sales) {}

protected:
    void showMenu() const override;
    int maxChoice() const override { return 5; }
    bool handle(int choice) override;

private:
    void makeSale();
    void showMySales();

    AuthService& auth_;
    ProductService& products_;
    SaleService& sales_;
};

} // namespace salon
