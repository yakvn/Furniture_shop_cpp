// AuthMenu.h - стартовое меню: вход в систему или подача заявки на регистрацию.
#pragma once
#include "AuthService.h"
#include "Menu.h"
#include "ProductService.h"
#include "SaleService.h"

namespace salon {

class AuthMenu : public Menu {
public:
    AuthMenu(AuthService& auth, ProductService& products, SaleService& sales)
        : auth_(auth), products_(products), sales_(sales) {}

protected:
    void showMenu() const override;
    int maxChoice() const override { return 2; }
    bool handle(int choice) override;
    bool pauseAfterAction() const override { return false; }

private:
    void loginUser();
    void registerUser();

    AuthService& auth_;
    ProductService& products_;
    SaleService& sales_;
};

} // namespace salon
