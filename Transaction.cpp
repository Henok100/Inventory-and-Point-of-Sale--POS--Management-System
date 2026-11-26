#include "Transaction.h"
#include <iomanip>
#include <iostream>

Transaction::Transaction(int id, const std::string& time, const std::vector<CartItem>& purchasedItems)
    : transactionId(id), timestamp(time), items(purchasedItems), totalAmount(0.0) {
    for (const CartItem& item : items) {
        totalAmount += item.getSubtotal();
    }
}

int Transaction::getTransactionId() const {
    return transactionId;
}

std::string Transaction::getTimestamp() const {
    return timestamp;
}

double Transaction::getTotalAmount() const {
    return totalAmount;
}

const std::vector<CartItem>& Transaction::getItems() const {
    return items;
}

int Transaction::getTotalUnitsSold() const {
    int units = 0;
    for (const CartItem& item : items) {
        units += item.quantity;
    }
    return units;
}

void Transaction::displaySummary() const {
    std::cout << "TXN #" << transactionId
              << " | Date: " << timestamp
              << " | Items: " << getTotalUnitsSold()
              << " | Total: " << std::fixed << std::setprecision(2) << totalAmount << " ETB\n";
}