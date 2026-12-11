#include "ProductService.h"

#include <algorithm>

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

const std::vector<std::string>& ProductService::categories() {
    static const std::vector<std::string> list = {"Диваны", "Кресла", "Кровати", "Столы",
                                                  "Стулья", "Шкафы", "Тумбы", "Прочее"};
    return list;
}

ProductService::ProductPtr ProductService::add(const std::string& name, const std::string& category,
                                               double purchasePrice, double salePrice, int quantity) {
    ProductPtr product = std::make_shared<Product>(Product::generateId(), name, category,
                                                   purchasePrice, salePrice, quantity);
    // Используем перегруженный operator== для поиска дубликата
    auto duplicate = store_.products().findIf([&](const Product& p) { return p == *product; });
    if (duplicate) {
        throw err::DuplicateError("товар «" + name + "» в категории «" + category + "» уже есть в каталоге");
    }
    store_.products().add(product);
    store_.saveProducts();
    return product;
}

ProductService::ProductPtr ProductService::getById(int id) const {
    auto product = store_.products().findIf([&](const Product& p) { return p.id() == id; });
    if (!product) throw err::NotFoundError("товар с ID " + std::to_string(id) + " не найден");
    return product;
}

void ProductService::remove(int id) {
    if (!store_.products().removeIf([&](const Product& p) { return p.id() == id; })) {
        throw err::NotFoundError("товар с ID " + std::to_string(id) + " не найден");
    }
    store_.saveProducts();
}

std::vector<ProductService::ProductPtr> ProductService::search(const std::string& namePart) const {
    return store_.products().filter([&](const Product& p) { return utils::containsIgnoreCase(p.name(), namePart); });
}

std::vector<ProductService::ProductPtr> ProductService::search(double minPrice, double maxPrice) const {
    return store_.products().filter([&](const Product& p) {
        return p.salePrice() >= minPrice && p.salePrice() <= maxPrice;
    });
}

std::vector<ProductService::ProductPtr> ProductService::byCategory(const std::string& category) const {
    return store_.products().filter([&](const Product& p) { return p.category() == category; });
}

std::vector<ProductService::ProductPtr> ProductService::inStock() const {
    return store_.products().filter([](const Product& p) { return p.quantity() > 0; });
}

std::vector<ProductService::ProductPtr> ProductService::sorted(std::vector<ProductPtr> list,
                                                               ProductSort key, bool ascending) const {
    auto lessThan = [key](const ProductPtr& a, const ProductPtr& b) {
        switch (key) {
            case ProductSort::ByName:     return *a < *b;
            case ProductSort::ByPrice:    return a->salePrice() < b->salePrice();
            case ProductSort::ByQuantity: return a->quantity() < b->quantity();
            default:                      return a->margin() < b->margin();
        }
    };
    std::stable_sort(list.begin(), list.end(), [&](const ProductPtr& a, const ProductPtr& b) {
        return ascending ? lessThan(a, b) : lessThan(b, a);
    });
    return list;
}

} // namespace salon
