// ProductService.h - бизнес-логика работы с каталогом товаров: CRUD, поиск, фильтрация, сортировка.
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "DataStore.h"
#include "Product.h"

namespace salon {

enum class ProductSort { ByName, ByPrice, ByQuantity, ByMargin };

class ProductService {
public:
    using ProductPtr = std::shared_ptr<Product>;

    explicit ProductService(DataStore& store) : store_(store) {}

    static const std::vector<std::string>& categories();   // статический метод: список категорий

    ProductPtr add(const std::string& name, const std::string& category,
                   double purchasePrice, double salePrice, int quantity);
    ProductPtr getById(int id) const;
    void remove(int id);
    void save() { store_.saveProducts(); }

    std::vector<ProductPtr> all() const { return store_.products().all(); }

    // Перегрузка методов: поиск по названию и поиск по диапазону цен
    std::vector<ProductPtr> search(const std::string& namePart) const;
    std::vector<ProductPtr> search(double minPrice, double maxPrice) const;

    std::vector<ProductPtr> byCategory(const std::string& category) const;
    std::vector<ProductPtr> inStock() const;
    std::vector<ProductPtr> sorted(std::vector<ProductPtr> list, ProductSort key, bool ascending) const;

private:
    DataStore& store_;
};

} // namespace salon
