// DataStore.h - хранилище данных программы: три репозитория в памяти + три файла на диске.
#pragma once
#include "Account.h"
#include "FileStorage.h"
#include "Product.h"
#include "Repository.h"
#include "Sale.h"

namespace salon {

class DataStore {
public:
    DataStore();

    void loadAll();            // чтение всех файлов при запуске
    void saveAccounts() const;
    void saveProducts() const;
    void saveSales() const;

    Repository<Account>& accounts() { return accounts_; }
    Repository<Product>& products() { return products_; }
    Repository<Sale>& sales() { return sales_; }
    const Repository<Account>& accounts() const { return accounts_; }
    const Repository<Product>& products() const { return products_; }
    const Repository<Sale>& sales() const { return sales_; }

private:
    void addDemoProducts();    // демонстрационные товары при самом первом запуске

    Repository<Account> accounts_;
    Repository<Product> products_;
    Repository<Sale> sales_;
    FileStorage<Account> accountFile_;
    FileStorage<Product> productFile_;
    FileStorage<Sale> saleFile_;
};

} // namespace salon
