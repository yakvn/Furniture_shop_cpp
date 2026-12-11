#include "Report.h"

#include <iostream>

#include "Utils.h"

namespace salon {

Report::Report(std::vector<std::shared_ptr<Sale>> sales, const std::string& dateFrom,
               const std::string& dateTo, const std::string& seller)
    : sales_(std::move(sales)), dateFrom_(dateFrom), dateTo_(dateTo), seller_(seller) {
    for (const auto& s : sales_) {
        revenue_ += s->revenue();
        cost_ += s->cost();
        items_ += s->quantity();
        profitByCategory_[s->category()] += s->profit();
        profitBySeller_[s->sellerLogin()] += s->profit();
        profitByProduct_[s->productName()] += s->profit();
    }
}

double Report::profitabilityPercent() const {
    return revenue_ > 0 ? totalProfit() / revenue_ * 100.0 : 0.0;
}

static void writeMap(std::ostream& out, const std::string& title, const std::map<std::string, double>& data) {
    out << "\n" << title << ":\n";
    for (const auto& item : data) {
        out << "  " << utils::padRight(item.first, 30) << utils::padLeft(utils::money(item.second), 12) << " BYN\n";
    }
}

std::ostream& operator<<(std::ostream& out, const Report& r) {
    out << "\n" << std::string(90, '=') << "\n";
    out << "  ОТЧЁТ О ПРИБЫЛИ ОТ ПРОДАЖ (мебельный салон)\n";
    out << std::string(90, '=') << "\n";
    out << "Дата формирования: " << utils::currentDate() << "\n";
    out << "Период:            " << (r.dateFrom_ == "0000-00-00" ? "с начала" : r.dateFrom_) << " - "
        << (r.dateTo_ == "9999-99-99" ? "по сегодня" : r.dateTo_) << "\n";
    out << "Продавец:          " << (r.seller_.empty() ? "все" : r.seller_) << "\n\n";

    writeSaleTable(out, r.sales_);

    out << "\n" << std::string(90, '-') << "\n";
    out << "Количество продаж:     " << r.salesCount() << "\n";
    out << "Продано единиц:        " << r.items_ << "\n";
    out << "Выручка:               " << utils::money(r.revenue_) << " BYN\n";
    out << "Себестоимость:         " << utils::money(r.cost_) << " BYN\n";
    out << "ПРИБЫЛЬ:               " << utils::money(r.totalProfit()) << " BYN\n";
    out << "Рентабельность продаж: " << utils::fixed(r.profitabilityPercent(), 1) << " %\n";

    if (!r.sales_.empty()) {
        writeMap(out, "Прибыль по категориям", r.profitByCategory_);
        writeMap(out, "Прибыль по продавцам", r.profitBySeller_);

        auto best = r.profitByProduct_.begin();
        for (auto it = r.profitByProduct_.begin(); it != r.profitByProduct_.end(); ++it) {
            if (it->second > best->second) best = it;
        }
        out << "\nСамый прибыльный товар: " << best->first << " (" << utils::money(best->second) << " BYN)\n";
    }
    out << std::string(90, '=') << "\n";
    return out;
}

} // namespace salon
