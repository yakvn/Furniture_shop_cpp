// Product.h - товар мебельного салона.
#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace salon {

class Product {
public:
    Product() = default;
    Product(int id, const std::string& name, const std::string& category,
            double purchasePrice, double salePrice, int quantity);

    // Встроенные (inline) методы доступа
    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& category() const { return category_; }
    double purchasePrice() const { return purchasePrice_; }
    double salePrice() const { return salePrice_; }
    int quantity() const { return quantity_; }
    double margin() const { return salePrice_ - purchasePrice_; }   // прибыль с одной единицы

    // Методы-сеттеры с проверкой данных (инкапсуляция): при ошибке бросают ValidationError
    void setName(const std::string& name);
    void setCategory(const std::string& category);
    void setPurchasePrice(double price);
    void setSalePrice(double price);
    void setQuantity(int quantity);
    void reduceStock(int amount);      // списание при продаже, StockError если не хватает
    void increaseStock(int amount);    // возврат на склад при отмене продажи

    // Статические методы: генерация уникальных идентификаторов
    static int generateId();
    static void syncNextId(int maxExistingId);

    static std::shared_ptr<Product> parse(const std::string& line);

    // Перегруженные операторы
    bool operator==(const Product& other) const;   // одинаковые название и категория
    bool operator<(const Product& other) const;    // сравнение по названию (без учёта регистра)

    friend std::ostream& operator<<(std::ostream& out, const Product& product);
    friend std::istream& operator>>(std::istream& in, Product& product);

private:
    static int nextId_;   // статическое поле

    int id_ = 0;
    std::string name_;
    std::string category_;
    double purchasePrice_ = 0;
    double salePrice_ = 0;
    int quantity_ = 0;
};

void writeProductTable(std::ostream& out, const std::vector<std::shared_ptr<Product>>& products);

} // namespace salon
