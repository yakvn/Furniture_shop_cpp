// Dialogs.h - диалоги, общие для меню администратора и пользователя.
#pragma once
#include <string>

#include "AuthService.h"
#include "ProductService.h"
#include "SaleService.h"

namespace salon {
namespace ui {

std::string chooseCategory();                                   // выбор категории из списка
void browseProducts(ProductService& products);                  // просмотр, поиск, фильтры, сортировка
void runReportDialog(SaleService& sales, const std::string& seller);   // отчёт за период (+ сохранение в файл)
void changePasswordDialog(AuthService& auth, Account& account);

} // namespace ui
} // namespace salon
