#include "Sale.h"

#include <iostream>
#include <sstream>

#include "Exceptions.h"
#include "Utils.h"

namespace salon {

int Sale::nextId_ = 1;

Sale::Sale(int id, const std::string& date, int productId, const std::string& productName,
           const std::string& category, int quantity, double purchasePrice, double unitPrice,
           int discountPercent, const std::string& sellerLogin, const std::string& customer)
    : id_(id), date_(date), productId_(productId), productName_(productName), category_(category),
      quantity_(quantity), purchasePrice_(purchasePrice), unitPrice_(unitPrice),
      discountPercent_(discountPercent), sellerLogin_(sellerLogin), customer_(customer) {
    if (id <= 0 || productId <= 0) throw err::ValidationError("некорректный идентификатор");
    if (!utils::isValidDate(date)) throw err::ValidationError("некорректная дата продажи");
    if (quantity <= 0) throw err::ValidationError("количество должно быть положительным");
    if (purchasePrice <= 0 || unitPrice <= 0) throw err::ValidationError("цены должны быть положительными");
    if (discountPercent < 0 || discountPercent > 100) throw err::ValidationError("скидка должна быть от 0 до 100%");
    if (productName.empty() || sellerLogin.empty()) throw err::ValidationError("пустое название или продавец");
    if (utils::hasForbiddenChars(productName) || utils::hasForbiddenChars(customer)) {
        throw err::ValidationError("недопустимые символы в тексте");
    }
}

int Sale::generateId() { return nextId_++; }

void Sale::syncNextId(int maxExistingId) {
    if (maxExistingId >= nextId_) nextId_ = maxExistingId + 1;
}

std::shared_ptr<Sale> Sale::parse(const std::string& line) {
    std::shared_ptr<Sale> sale = std::make_shared<Sale>();
    std::istringstream stream(line);
    if (!(stream >> *sale)) throw err::ValidationError("некорректная запись о продаже");
    return sale;
}

// Формат: id;дата;id_товара;товар;категория;кол-во;закупка;цена;скидка;продавец;покупатель
std::ostream& operator<<(std::ostream& out, const Sale& s) {
    out << s.id_ << ';' << s.date_ << ';' << s.productId_ << ';' << s.productName_ << ';' << s.category_ << ';'
        << s.quantity_ << ';' << utils::money(s.purchasePrice_) << ';' << utils::money(s.unitPrice_) << ';'
        << s.discountPercent_ << ';' << s.sellerLogin_ << ';' << s.customer_ << '\n';
    return out;
}

std::istream& operator>>(std::istream& in, Sale& s) {
    std::string line;
    if (!std::getline(in, line)) return in;
    std::vector<std::string> f = utils::split(line, ';');
    int id = 0, productId = 0, quantity = 0, discount = 0;
    double buy = 0, price = 0;
    if (f.size() != 11 || !utils::toInt(f[0], id) || !utils::toInt(f[2], productId) ||
        !utils::toInt(f[5], quantity) || !utils::toDouble(f[6], buy) || !utils::toDouble(f[7], price) ||
        !utils::toInt(f[8], discount)) {
        in.setstate(std::ios::failbit);
        return in;
    }
    try {
        s = Sale(id, f[1], productId, f[3], f[4], quantity, buy, price, discount, f[9], f[10]);
    } catch (const err::ValidationError&) {
        in.setstate(std::ios::failbit);
    }
    return in;
}

void writeSaleTable(std::ostream& out, const std::vector<std::shared_ptr<Sale>>& sales) {
    if (sales.empty()) {
        out << "Продаж не найдено.\n";
        return;
    }
    out << utils::padLeft("ID", 4) << " " << utils::padRight("Дата", 10) << " " << utils::padRight("Товар", 24) << " "
        << utils::padLeft("Кол.", 4) << " " << utils::padLeft("Скидка", 6) << " " << utils::padLeft("Выручка", 10) << " "
        << utils::padLeft("Прибыль", 10) << " " << utils::padRight("Продавец", 12) << "\n";
    out << std::string(90, '-') << "\n";
    for (const auto& s : sales) {
        out << utils::padLeft(std::to_string(s->id()), 4) << " " << utils::padRight(s->date(), 10) << " "
            << utils::padRight(s->productName(), 24) << " " << utils::padLeft(std::to_string(s->quantity()), 4) << " "
            << utils::padLeft(std::to_string(s->discountPercent()) + "%", 6) << " "
            << utils::padLeft(utils::money(s->revenue()), 10) << " " << utils::padLeft(utils::money(s->profit()), 10) << " "
            << utils::padRight(s->sellerLogin(), 12) << "\n";
    }
}

void writeReceipt(std::ostream& out, const Sale& s) {
    out << "\n" << std::string(44, '=') << "\n";
    out << "  ЗАКАЗ № " << s.id() << "\n";
    out << std::string(44, '=') << "\n";
    out << "Дата:             " << s.date() << "\n";
    out << "Покупатель:       " << (s.customer().empty() ? "-" : s.customer()) << "\n";
    out << "Товар:            " << s.productName() << " (" << s.category() << ")\n";
    out << "Количество:       " << s.quantity() << "\n";
    out << "Цена за единицу:  " << utils::money(s.unitPrice()) << " BYN\n";
    out << "Скидка:           " << s.discountPercent() << "%\n";
    out << "Цена со скидкой:  " << utils::money(s.finalUnitPrice()) << " BYN\n";
    out << std::string(44, '-') << "\n";
    out << "К ОПЛАТЕ:         " << utils::money(s.revenue()) << " BYN\n";
    out << "Прибыль салона:   " << utils::money(s.profit()) << " BYN\n";
    out << "Продавец:         " << s.sellerLogin() << "\n";
    out << std::string(44, '=') << "\n";
}

} // namespace salon
