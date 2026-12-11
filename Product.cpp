#include "Product.h"

#include <iostream>
#include <sstream>

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

int Product::nextId_ = 1;

Product::Product(int id, const std::string& name, const std::string& category,
                 double purchasePrice, double salePrice, int quantity) {
    if (id <= 0) throw err::ValidationError("идентификатор товара должен быть положительным");
    id_ = id;
    setName(name);
    setCategory(category);
    setPurchasePrice(purchasePrice);
    setSalePrice(salePrice);
    setQuantity(quantity);
}

void Product::setName(const std::string& name) {
    if (name.empty() || utils::hasForbiddenChars(name)) {
        throw err::ValidationError("некорректное название товара");
    }
    name_ = name;
}

void Product::setCategory(const std::string& category) {
    if (category.empty() || utils::hasForbiddenChars(category)) {
        throw err::ValidationError("некорректная категория товара");
    }
    category_ = category;
}

void Product::setPurchasePrice(double price) {
    if (price <= 0) throw err::ValidationError("закупочная цена должна быть больше нуля");
    purchasePrice_ = price;
}

void Product::setSalePrice(double price) {
    if (price <= 0) throw err::ValidationError("цена продажи должна быть больше нуля");
    salePrice_ = price;
}

void Product::setQuantity(int quantity) {
    if (quantity < 0) throw err::ValidationError("остаток не может быть отрицательным");
    quantity_ = quantity;
}

void Product::reduceStock(int amount) {
    if (amount <= 0) throw err::ValidationError("количество должно быть положительным");
    if (amount > quantity_) {
        throw err::StockError("недостаточно товара на складе (доступно: " + std::to_string(quantity_) + ")");
    }
    quantity_ -= amount;
}

void Product::increaseStock(int amount) {
    if (amount <= 0) throw err::ValidationError("количество должно быть положительным");
    quantity_ += amount;
}

int Product::generateId() { return nextId_++; }

void Product::syncNextId(int maxExistingId) {
    if (maxExistingId >= nextId_) nextId_ = maxExistingId + 1;
}

bool Product::operator==(const Product& other) const {
    return utils::toLower(name_) == utils::toLower(other.name_) &&
           utils::toLower(category_) == utils::toLower(other.category_);
}

bool Product::operator<(const Product& other) const {
    return utils::toLower(name_) < utils::toLower(other.name_);
}

std::shared_ptr<Product> Product::parse(const std::string& line) {
    std::shared_ptr<Product> product = std::make_shared<Product>();   // динамическое выделение памяти
    std::istringstream stream(line);
    if (!(stream >> *product)) throw err::ValidationError("некорректная запись товара");
    return product;
}

// Формат строки: id;название;категория;закупочная_цена;цена_продажи;остаток
std::ostream& operator<<(std::ostream& out, const Product& p) {
    out << p.id_ << ';' << p.name_ << ';' << p.category_ << ';' << utils::money(p.purchasePrice_) << ';'
        << utils::money(p.salePrice_) << ';' << p.quantity_ << '\n';
    return out;
}

std::istream& operator>>(std::istream& in, Product& p) {
    std::string line;
    if (!std::getline(in, line)) return in;
    std::vector<std::string> f = utils::split(line, ';');
    int id = 0, quantity = 0;
    double buy = 0, sell = 0;
    if (f.size() != 6 || !utils::toInt(f[0], id) || !utils::toDouble(f[3], buy) ||
        !utils::toDouble(f[4], sell) || !utils::toInt(f[5], quantity)) {
        in.setstate(std::ios::failbit);
        return in;
    }
    try {
        p = Product(id, f[1], f[2], buy, sell, quantity);
    } catch (const err::ValidationError&) {
        in.setstate(std::ios::failbit);
    }
    return in;
}

void writeProductTable(std::ostream& out, const std::vector<std::shared_ptr<Product>>& products) {
    if (products.empty()) {
        out << "Ничего не найдено.\n";
        return;
    }
    out << utils::padLeft("ID", 4) << " " << utils::padRight("Название", 30) << " "
        << utils::padRight("Категория", 10) << " " << utils::padLeft("Закуп.", 9) << " "
        << utils::padLeft("Цена", 9) << " " << utils::padLeft("Остаток", 8) << "\n";
    out << std::string(76, '-') << "\n";
    for (const auto& p : products) {
        out << utils::padLeft(std::to_string(p->id()), 4) << " " << utils::padRight(p->name(), 30) << " "
            << utils::padRight(p->category(), 10) << " " << utils::padLeft(utils::money(p->purchasePrice()), 9) << " "
            << utils::padLeft(utils::money(p->salePrice()), 9) << " "
            << utils::padLeft(std::to_string(p->quantity()), 8) << "\n";
    }
}

} // namespace salon
