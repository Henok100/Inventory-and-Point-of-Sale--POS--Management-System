#include "SalesManager.h"
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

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
        currentCart[static_cast<size_t>(existingIndex)].quantity = totalRequested;
        // Refresh latest price/name snapshot while in cart
        currentCart[static_cast<size_t>(existingIndex)].productName = product->getName();
        currentCart[static_cast<size_t>(existingIndex)].unitPrice = product->getPrice();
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

    if (quantity <= 0 || quantity > currentCart[index].quantity) {
    return false;
    }

    if (quantity == currentCart[index].quantity) {
    currentCart.erase(currentCart.begin() + index);
    } else {
        currentCart[index].quantity -= quantity;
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

    // 1. Re-verify availability for every item before changing stock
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

    // 3. Create & store permanent Transaction record
    Transaction completedTxn(nextTransactionId++, getCurrentTimestamp(), currentCart);
    transactions.push_back(completedTxn);

    // 4. Present receipt
    if (printReceipt) {
        std::cout << '\n';
        receiptPrinter.printToConsole(completedTxn);
    }
    if (!receiptFilePath.empty()) {
        receiptPrinter.saveToTextFile(completedTxn, receiptFilePath);
    }

    // 5. Clear active cart and persist transaction history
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

    // Format per line: TXN|<id>|<timestamp>|<itemCount>|<id1;name1;price1;qty1>|...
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
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string tag, idStr, timestamp, countStr;

        if (!std::getline(ss, tag, '|') || tag != "TXN" ||
            !std::getline(ss, idStr, '|') ||
            !std::getline(ss, timestamp, '|') ||
            !std::getline(ss, countStr, '|')) {
            continue;
        }

        try {
            int id = std::stoi(idStr);
            size_t itemCount = static_cast<size_t>(std::stoul(countStr));
            std::vector<CartItem> parsedItems;
            bool ok = true;

            for (size_t i = 0; i < itemCount; ++i) {
                std::string itemToken;
                if (!std::getline(ss, itemToken, '|')) {
                    ok = false;
                    break;
                }

                std::stringstream itemStream(itemToken);
                std::string pId, pName, priceStr, qtyStr;
                if (std::getline(itemStream, pId, ';') &&
                    std::getline(itemStream, pName, ';') &&
                    std::getline(itemStream, priceStr, ';') &&
                    std::getline(itemStream, qtyStr)) {
                    CartItem item;
                    item.productId = pId;
                    item.productName = pName;
                    item.unitPrice = std::stod(priceStr);
                    item.quantity = std::stoi(qtyStr);
                    parsedItems.push_back(item);
                } else {
                    ok = false;
                    break;
                }
            }

            if (ok && !parsedItems.empty()) {
                loadedTxns.emplace_back(id, timestamp, parsedItems);
                if (id > highestId) {
                    highestId = id;
                }
            }
        } catch (...) {
            // Skip malformed lines safely
        }
    }

    transactions = loadedTxns;
    nextTransactionId = highestId + 1;
    return true;
}