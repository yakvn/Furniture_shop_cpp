#include "SaleService.h"

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

SaleService::SalePtr SaleService::sell(int productId, int quantity, int discountPercent,
                                       const std::string& sellerLogin, const std::string& customer) {
    auto product = store_.products().findIf([&](const Product& p) { return p.id() == productId; });
    if (!product) throw err::NotFoundError("товар с ID " + std::to_string(productId) + " не найден");

    product->reduceStock(quantity);   // StockError, если товара не хватает

    SalePtr sale = std::make_shared<Sale>(Sale::generateId(), utils::currentDate(), product->id(),
                                          product->name(), product->category(), quantity,
                                          product->purchasePrice(), product->salePrice(),
                                          discountPercent, sellerLogin, customer);
    store_.sales().add(sale);
    store_.saveProducts();
    store_.saveSales();
    return sale;
}

void SaleService::cancel(int saleId) {
    auto sale = store_.sales().findIf([&](const Sale& s) { return s.id() == saleId; });
    if (!sale) throw err::NotFoundError("продажа с ID " + std::to_string(saleId) + " не найдена");

    // Если товар ещё есть в каталоге - возвращаем его на склад
    auto product = store_.products().findIf([&](const Product& p) { return p.id() == sale->productId(); });
    if (product) {
        product->increaseStock(sale->quantity());
        store_.saveProducts();
    }
    store_.sales().removeIf([&](const Sale& s) { return s.id() == saleId; });
    store_.saveSales();
}

std::vector<SaleService::SalePtr> SaleService::bySeller(const std::string& login) const {
    return store_.sales().filter([&](const Sale& s) { return s.sellerLogin() == login; });
}

Report SaleService::makeReport(const std::string& dateFrom, const std::string& dateTo,
                               const std::string& seller) const {
    // Даты в формате ГГГГ-ММ-ДД корректно сравниваются как обычные строки
    auto selected = store_.sales().filter([&](const Sale& s) {
        return s.date() >= dateFrom && s.date() <= dateTo && (seller.empty() || s.sellerLogin() == seller);
    });
    return Report(selected, dateFrom, dateTo, seller);
}

} // namespace salon
