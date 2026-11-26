#include "Receipt.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

Receipt::Receipt(const std::string& shopName, const std::string& curr)
    : storeName(shopName), currency(curr) {}

std::string Receipt::formatReceiptText(const Transaction& txn) const {
    std::ostringstream out;
    out << "========================================\n"
        << "        " << storeName << " RECEIPT\n"
        << "========================================\n"
        << "Transaction ID : " << txn.getTransactionId() << "\n"
        << "Date & Time    : " << txn.getTimestamp() << "\n"
        << "----------------------------------------\n"
        << std::left << std::setw(18) << "Item"
        << std::right << std::setw(5) << "Qty"
        << std::setw(9) << "Price"
        << std::setw(10) << "Subtotal" << "\n";

    for (const CartItem& item : txn.getItems()) {
        out << std::left << std::setw(18) << item.productName.substr(0, 17)
            << std::right << std::setw(5) << item.quantity
            << std::setw(9) << std::fixed << std::setprecision(2) << item.unitPrice
            << std::setw(10) << std::fixed << std::setprecision(2) << item.getSubtotal() << "\n";
    }

    out << "----------------------------------------\n"
        << "TOTAL: " << std::fixed << std::setprecision(2)
        << txn.getTotalAmount() << " " << currency << "\n"
        << "========================================\n"
        << "      Thank you for your purchase!\n"
        << "========================================\n";

    return out.str();
}

void Receipt::printToConsole(const Transaction& txn) const {
    std::cout << formatReceiptText(txn);
}

bool Receipt::saveToTextFile(const Transaction& txn, const std::string& filePath) const {
    std::ofstream outFile(filePath);
    if (!outFile.is_open()) {
        return false;
    }
    outFile << formatReceiptText(txn);
    return true;
}