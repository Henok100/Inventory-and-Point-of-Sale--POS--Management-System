#ifndef SALES_MANAGER_H
#define SALES_MANAGER_H

#include "CartItem.h"
#include "Inventory.h"
#include "Receipt.h"
#include "Transaction.h"
#include <string>
#include <vector>

class SalesManager {
private:
    Inventory& inventory;
    Receipt receiptPrinter;
    std::vector<CartItem> currentCart;
    std::vector<Transaction> transactions;
    std::string salesFilePath;
    int nextTransactionId;

    int findCartItemIndex(const std::string& productId) const;
    static std::string getCurrentTimestamp();

public:
    explicit SalesManager(Inventory& inv,
                          const std::string& filePath = "transactions.txt",
                          const std::string& shopName = "Electronics Shop",
                          const std::string& currency = "ETB");

    // Active cart operations (POS-01, POS-02, POS-03, POS-08, POS-09)
    bool addItemToCart(const std::string& productId, int quantity);
    bool removeItemFromCart(const std::string& productId, int quantity);
    double calculateCartTotal() const;
    void displayCurrentCart() const;
    void cancelSale();

    // Finalize purchase (POS-04, POS-05, POS-06)
    bool completeSale(bool printReceipt = true, const std::string& receiptFilePath = "");

    // History, reporting & persistence (POS-06, POS-07)
    void displayTransactionHistory() const;
    void generateSalesReport(const std::string& startDate, const std::string& endDate) const;
    bool saveTransactionsToFile() const;
    bool loadTransactionsFromFile();
};

#endif // SALES_MANAGER_H