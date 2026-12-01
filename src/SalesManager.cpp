#include "SalesManager.h"
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

bool parseCartItemToken(const std::string& token, CartItem& outItem) {
    std::stringstream itemStream(token);
    std::string pId, pName, priceStr, qtyStr;

    if (!(std::getline(itemStream, pId, ';') &&
          std::getline(itemStream, pName, ';') &&
          std::getline(itemStream, priceStr, ';') &&
          std::getline(itemStream, qtyStr))) {
        return false;
    }

    try {
        double price = std::stod(priceStr);
        int qty = std::stoi(qtyStr);
        if (pId.empty() || pName.empty() || price <= 0.0 || qty <= 0) {
            return false;
        }

        outItem.productId = pId;
        outItem.productName = pName;
        outItem.unitPrice = price;
        outItem.quantity = qty;
        return true;
    } catch (...) {
        return false;
    }
}

bool parseTransactionLine(const std::string& line, Transaction& outTxn) {
    if (line.empty()) {
        return false;
    }

    std::stringstream ss(line);
    std::string tag, idStr, timestamp, countStr;

    if (!std::getline(ss, tag, '|') || tag != "TXN" ||
        !std::getline(ss, idStr, '|') ||
        !std::getline(ss, timestamp, '|') ||
        !std::getline(ss, countStr, '|')) {
        return false;
    }

    try {
        int id = std::stoi(idStr);
        size_t itemCount = static_cast<size_t>(std::stoul(countStr));
        std::vector<CartItem> parsedItems;
        parsedItems.reserve(itemCount);

        for (size_t i = 0; i < itemCount; ++i) {
            std::string itemToken;
            CartItem item;
            if (!std::getline(ss, itemToken, '|') || !parseCartItemToken(itemToken, item)) {
                return false;
            }
            parsedItems.push_back(item);
        }

        if (parsedItems.empty()) {
            return false;
        }

        outTxn = Transaction(id, timestamp, parsedItems);
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace

SalesManager::SalesManager(Inventory& inv,
                           const std::string& filePath,
                           const std::string& shopName,
                           const std::string& currency)
    : inventory(inv),
      receiptPrinter(shopName, currency),
      salesFilePath(filePath),
      nextTransactionId(1001) {}

int SalesManager::findCartItemIndex(const std::string& productId) const {
    for (size_t i = 0; i < currentCart.size(); ++i) {
        if (currentCart[i].productId == productId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::string SalesManager::getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm localTm{};
#if defined(_WIN32)
    localtime_s(&localTm, &now);
#else
    localtime_r(&now, &localTm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&localTm, "%Y-%m-%d %H:%M");
    return oss.str();
}

bool SalesManager::addItemToCart(const std::string& productId, int quantity) {
    if (quantity <= 0) {
        return false;
    }

    const Product* product = inventory.findProductById(productId);
    if (product == nullptr) {
        return false;
    }

    int existingIndex = findCartItemIndex(productId);
    int currentQtyInCart = (existingIndex != -1)
                             ? currentCart[static_cast<size_t>(existingIndex)].quantity
                             : 0;
    int totalRequested = currentQtyInCart + quantity;

    if (!inventory.hasSufficientStock(productId, totalRequested)) {
        return false;
    }

    if (existingIndex != -1) {
        CartItem& existing = currentCart[static_cast<size_t>(existingIndex)];
        existing.quantity = totalRequested;
        existing.productName = product->getName();
        existing.unitPrice = product->getPrice();
    } else {
        CartItem item;
        item.productId = product->getID();
        item.productName = product->getName();
        item.unitPrice = product->getPrice();
        item.quantity = quantity;
        currentCart.push_back(item);
    }

    return true;
}

bool SalesManager::removeItemFromCart(const std::string& productId, int quantity) {
    int index = findCartItemIndex(productId);
    if (index == -1) {
        return false;
    }

    size_t idx = static_cast<size_t>(index);
    if (quantity <= 0 || quantity > currentCart[idx].quantity) {
        return false;
    }

    if (quantity == currentCart[idx].quantity) {
        currentCart.erase(currentCart.begin() + index);
    } else {
        currentCart[idx].quantity -= quantity;
    }
    return true;
}

double SalesManager::calculateCartTotal() const {
    double total = 0.0;
    for (const CartItem& item : currentCart) {
        total += item.getSubtotal();
    }
    return total;
}

void SalesManager::displayCurrentCart() const {
    if (currentCart.empty()) {
        std::cout << "Current cart is empty.\n";
        return;
    }

    std::cout << "\n--- Active Shopping Cart ---\n";
    for (const CartItem& item : currentCart) {
        std::cout << item.productId << " | " << item.productName
                  << " | Qty: " << item.quantity
                  << " | Unit: " << std::fixed << std::setprecision(2) << item.unitPrice << " ETB"
                  << " | Subtotal: " << item.getSubtotal() << " ETB\n";
    }
    std::cout << "Cart Total: " << std::fixed << std::setprecision(2)
              << calculateCartTotal() << " ETB\n";
}

void SalesManager::cancelSale() {
    currentCart.clear();
}

bool SalesManager::completeSale(bool printReceipt, const std::string& receiptFilePath) {
    if (currentCart.empty()) {
        return false;
    }

    // 1. Verify stock for all cart items before deducting anything
    for (const CartItem& item : currentCart) {
        if (!inventory.hasSufficientStock(item.productId, item.quantity)) {
            return false;
        }
    }

    // 2. Deduct stock from Inventory
    for (const CartItem& item : currentCart) {
        if (!inventory.reduceStock(item.productId, item.quantity)) {
            return false;
        }
    }

    // 3. Record completed Transaction
    Transaction completedTxn(nextTransactionId++, getCurrentTimestamp(), currentCart);
    transactions.push_back(completedTxn);

    // 4. Display / save receipt
    if (printReceipt) {
        std::cout << '\n';
        receiptPrinter.printToConsole(completedTxn);
    }
    if (!receiptFilePath.empty()) {
        receiptPrinter.saveToTextFile(completedTxn, receiptFilePath);
    }

    // 5. Reset cart and save history
    currentCart.clear();
    saveTransactionsToFile();
    return true;
}

void SalesManager::displayTransactionHistory() const {
    if (transactions.empty()) {
        std::cout << "No completed transactions recorded yet.\n";
        return;
    }

    std::cout << "\n=== Transaction History ===\n";
    for (const Transaction& txn : transactions) {
        txn.displaySummary();
    }
}

void SalesManager::generateSalesReport(const std::string& startDate,
                                       const std::string& endDate) const {
    double totalRevenue = 0.0;
    int totalUnits = 0;
    int matchingTransactions = 0;

    for (const Transaction& txn : transactions) {
        std::string txnDate = (txn.getTimestamp().size() >= 10)
                                  ? txn.getTimestamp().substr(0, 10)
                                  : txn.getTimestamp();

        if (txnDate >= startDate && txnDate <= endDate) {
            ++matchingTransactions;
            totalUnits += txn.getTotalUnitsSold();
            totalRevenue += txn.getTotalAmount();
        }
    }

    std::cout << "\n=== Sales Report (" << startDate << " to " << endDate << ") ===\n"
              << "Completed Sales : " << matchingTransactions << "\n"
              << "Total Units Sold: " << totalUnits << "\n"
              << "Total Revenue   : " << std::fixed << std::setprecision(2)
              << totalRevenue << " ETB\n";
}

bool SalesManager::saveTransactionsToFile() const {
    std::ofstream outFile(salesFilePath);
    if (!outFile.is_open()) {
        return false;
    }

    for (const Transaction& txn : transactions) {
        const auto& txnItems = txn.getItems();
        outFile << "TXN|" << txn.getTransactionId() << '|'
                << txn.getTimestamp() << '|'
                << txnItems.size();

        for (const CartItem& item : txnItems) {
            outFile << '|' << item.productId << ';'
                    << item.productName << ';'
                    << std::fixed << std::setprecision(2) << item.unitPrice << ';'
                    << item.quantity;
        }
        outFile << '\n';
    }
    return true;
}

bool SalesManager::loadTransactionsFromFile() {
    std::ifstream inFile(salesFilePath);
    if (!inFile.is_open()) {
        return false;
    }

    std::vector<Transaction> loadedTxns;
    int highestId = 1000;
    std::string line;

    while (std::getline(inFile, line)) {
        Transaction txn(0, "", {});
        if (parseTransactionLine(line, txn)) {
            if (txn.getTransactionId() > highestId) {
                highestId = txn.getTransactionId();
            }
            loadedTxns.push_back(txn);
        }
    }

    transactions = loadedTxns;
    nextTransactionId = highestId + 1;
    return true;
}