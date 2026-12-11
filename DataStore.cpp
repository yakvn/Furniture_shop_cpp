#include "DataStore.h"

namespace salon {

DataStore::DataStore()
    : accountFile_("accounts.txt"), productFile_("products.txt"), saleFile_("sales.txt") {}

void DataStore::loadAll() {
    const bool firstRun = !productFile_.exists();

    accounts_.setAll(accountFile_.load());
    products_.setAll(productFile_.load());
    sales_.setAll(saleFile_.load());

    // Чтобы новые идентификаторы не совпали с уже сохранёнными
    int maxProductId = 0;
    for (const auto& p : products_.all()) maxProductId = std::max(maxProductId, p->id());
    Product::syncNextId(maxProductId);

    int maxSaleId = 0;
    for (const auto& s : sales_.all()) maxSaleId = std::max(maxSaleId, s->id());
    Sale::syncNextId(maxSaleId);

    if (firstRun) {
        addDemoProducts();
        saveProducts();
    }
}

void DataStore::saveAccounts() const { accountFile_.save(accounts_.all()); }
void DataStore::saveProducts() const { productFile_.save(products_.all()); }
void DataStore::saveSales() const { saleFile_.save(sales_.all()); }

void DataStore::addDemoProducts() {
    products_.add(std::make_shared<Product>(Product::generateId(), "Диван «Милан» угловой", "Диваны", 850, 1290, 5));
    products_.add(std::make_shared<Product>(Product::generateId(), "Кресло «Комфорт»", "Кресла", 210, 359, 12));
    products_.add(std::make_shared<Product>(Product::generateId(), "Кровать двуспальная «Лофт»", "Кровати", 520, 799, 6));
    products_.add(std::make_shared<Product>(Product::generateId(), "Стол обеденный раскладной", "Столы", 260, 449, 8));
    products_.add(std::make_shared<Product>(Product::generateId(), "Стул «Классик»", "Стулья", 35, 69, 40));
    products_.add(std::make_shared<Product>(Product::generateId(), "Шкаф-купе 3-дверный", "Шкафы", 640, 989, 4));
}

} // namespace salon
