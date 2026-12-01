#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "CartItem.h"
#include <string>
#include <vector>

class Transaction {
private:
    int transactionId;
    std::string timestamp;
    std::vector<CartItem> items;
    double totalAmount;

public:
    Transaction(int id, const std::string& time, const std::vector<CartItem>& purchasedItems);

    int getTransactionId() const;
    std::string getTimestamp() const;
    double getTotalAmount() const;
    const std::vector<CartItem>& getItems() const;

    int getTotalUnitsSold() const;
    void displaySummary() const;
};

#endif // TRANSACTION_H