// Sale.h - запись о продаже (заказ). Хранит «снимок» цен на момент продажи,
// поэтому прибыль не меняется при последующем изменении цен в каталоге.
#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace salon {

class Sale {
public:
    Sale() = default;
    Sale(int id, const std::string& date, int productId, const std::string& productName,
         const std::string& category, int quantity, double purchasePrice, double unitPrice,
         int discountPercent, const std::string& sellerLogin, const std::string& customer);

    int id() const { return id_; }
    const std::string& date() const { return date_; }
    int productId() const { return productId_; }
    const std::string& productName() const { return productName_; }
    const std::string& category() const { return category_; }
    int quantity() const { return quantity_; }
    double purchasePrice() const { return purchasePrice_; }
    double unitPrice() const { return unitPrice_; }
    int discountPercent() const { return discountPercent_; }
    const std::string& sellerLogin() const { return sellerLogin_; }
    const std::string& customer() const { return customer_; }

    // Финансовые показатели продажи
    double finalUnitPrice() const { return unitPrice_ * (100 - discountPercent_) / 100.0; }
    double revenue() const { return finalUnitPrice() * quantity_; }    // выручка
    double cost() const { return purchasePrice_ * quantity_; }         // себестоимость
    double profit() const { return revenue() - cost(); }               // прибыль

    static int generateId();
    static void syncNextId(int maxExistingId);
    static std::shared_ptr<Sale> parse(const std::string& line);

    friend std::ostream& operator<<(std::ostream& out, const Sale& sale);
    friend std::istream& operator>>(std::istream& in, Sale& sale);

private:
    static int nextId_;

    int id_ = 0;
    std::string date_;
    int productId_ = 0;
    std::string productName_;
    std::string category_;
    int quantity_ = 0;
    double purchasePrice_ = 0;
    double unitPrice_ = 0;
    int discountPercent_ = 0;
    std::string sellerLogin_;
    std::string customer_;
};

void writeSaleTable(std::ostream& out, const std::vector<std::shared_ptr<Sale>>& sales);
void writeReceipt(std::ostream& out, const Sale& sale);   // вывод заказа

} // namespace salon
