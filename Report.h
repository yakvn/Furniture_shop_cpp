// Report.h - отчёт о прибыли за период (итоги, разбивка по категориям, продавцам, товарам).
#pragma once
#include <iosfwd>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Sale.h"

namespace salon {

class Report {
public:
    Report(std::vector<std::shared_ptr<Sale>> sales, const std::string& dateFrom,
           const std::string& dateTo, const std::string& seller);

    double totalRevenue() const { return revenue_; }
    double totalCost() const { return cost_; }
    double totalProfit() const { return revenue_ - cost_; }
    double profitabilityPercent() const;
    int totalItems() const { return items_; }
    std::size_t salesCount() const { return sales_.size(); }

    // Оператор вывода работает и с std::cout, и с файловым потоком (сохранение отчёта в файл)
    friend std::ostream& operator<<(std::ostream& out, const Report& report);

private:
    std::vector<std::shared_ptr<Sale>> sales_;
    std::string dateFrom_, dateTo_, seller_;
    double revenue_ = 0;
    double cost_ = 0;
    int items_ = 0;
    std::map<std::string, double> profitByCategory_;
    std::map<std::string, double> profitBySeller_;
    std::map<std::string, double> profitByProduct_;
};

} // namespace salon
