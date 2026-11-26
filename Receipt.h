#ifndef RECEIPT_H
#define RECEIPT_H

#include "Transaction.h"
#include <string>

class Receipt {
private:
    std::string storeName;
    std::string currency;

    std::string formatReceiptText(const Transaction& txn) const;

public:
    explicit Receipt(const std::string& shopName = "Electronics Shop",
                     const std::string& curr = "ETB");

    void printToConsole(const Transaction& txn) const;
    bool saveToTextFile(const Transaction& txn, const std::string& filePath) const;
};

#endif // RECEIPT_H