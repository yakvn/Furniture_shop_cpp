// SaleService.h - оформление продаж, отмена продаж и формирование отчётов о прибыли.
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "DataStore.h"
#include "Report.h"
#include "Sale.h"

namespace salon {

class SaleService {
public:
    using SalePtr = std::shared_ptr<Sale>;

    explicit SaleService(DataStore& store) : store_(store) {}

    SalePtr sell(int productId, int quantity, int discountPercent,
                 const std::string& sellerLogin, const std::string& customer);
    void cancel(int saleId);   // отмена продажи: товар возвращается на склад

    std::vector<SalePtr> all() const { return store_.sales().all(); }
    std::vector<SalePtr> bySeller(const std::string& login) const;

    // dateFrom / dateTo в формате ГГГГ-ММ-ДД; seller == "" означает «все продавцы»
    Report makeReport(const std::string& dateFrom, const std::string& dateTo, const std::string& seller) const;

private:
    DataStore& store_;
};

} // namespace salon
