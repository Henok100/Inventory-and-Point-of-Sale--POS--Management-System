#include "Receipt.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

constexpr int kLineWidth = 42;
constexpr int kNameWidth = 18;
constexpr int kQtyWidth = 5;
constexpr int kPriceWidth = 9;
constexpr int kSubtotalWidth = 10;

void writeHeader(std::ostringstream& out, const std::string& storeName, const Transaction& txn) {
    out << std::string(kLineWidth, '=') << '\n'
        << "        " << storeName << " RECEIPT\n"
        << std::string(kLineWidth, '=') << '\n'
        << "Transaction ID : " << txn.getTransactionId() << '\n'
        << "Date & Time    : " << txn.getTimestamp() << '\n'
        << std::string(kLineWidth, '-') << '\n'
        << std::left << std::setw(kNameWidth) << "Item"
        << std::right << std::setw(kQtyWidth) << "Qty"
        << std::setw(kPriceWidth) << "Price"
        << std::setw(kSubtotalWidth) << "Subtotal" << '\n';
}

void writeItems(std::ostringstream& out, const Transaction& txn) {
    for (const CartItem& item : txn.getItems()) {
        std::string shortName = item.productName.substr(0, static_cast<size_t>(kNameWidth - 1));
        out << std::left << std::setw(kNameWidth) << shortName
            << std::right << std::setw(kQtyWidth) << item.quantity
            << std::setw(kPriceWidth) << std::fixed << std::setprecision(2) << item.unitPrice
            << std::setw(kSubtotalWidth) << std::fixed << std::setprecision(2) << item.getSubtotal()
            << '\n';
    }
}

void writeFooter(std::ostringstream& out, const Transaction& txn, const std::string& currency) {
    out << std::string(kLineWidth, '-') << '\n'
        << "TOTAL: " << std::fixed << std::setprecision(2)
        << txn.getTotalAmount() << " " << currency << '\n'
        << std::string(kLineWidth, '=') << '\n'
        << "      Thank you for your purchase!\n"
        << std::string(kLineWidth, '=') << '\n';
}

} // namespace

Receipt::Receipt(const std::string& shopName, const std::string& curr)
    : storeName(shopName), currency(curr) {}

std::string Receipt::formatReceiptText(const Transaction& txn) const {
    std::ostringstream out;
    writeHeader(out, storeName, txn);
    writeItems(out, txn);
    writeFooter(out, txn, currency);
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