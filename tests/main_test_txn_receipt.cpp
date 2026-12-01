#include "CartItem.h"
#include "Receipt.h"
#include "Transaction.h"
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Testing Transaction & Receipt ===\n\n";

    // 1. Build sample purchased items (simulating a customer cart)
    std::vector<CartItem> purchasedItems;
    purchasedItems.push_back(CartItem{"P001", "Mechanical Keyboard", 1550.0, 2});
    purchasedItems.push_back(CartItem{"P002", "Wireless Mouse", 850.0, 1});

    // 2. Create a completed Transaction
    Transaction txn(1001, "2026-11-26 15:45", purchasedItems);

    // 3. Check Transaction getters and summary
    std::cout << "-- Transaction Checks --\n";
    std::cout << "ID         : " << txn.getTransactionId() << '\n';
    std::cout << "Timestamp  : " << txn.getTimestamp() << '\n';
    std::cout << "Units Sold : " << txn.getTotalUnitsSold() << '\n';
    std::cout << "Total      : " << std::fixed << std::setprecision(2)
              << txn.getTotalAmount() << " ETB\n\n";

    std::cout << "-- Summary Line --\n";
    txn.displaySummary();
    std::cout << '\n';

    // 4. Print Receipt to console and save a copy to disk
    Receipt receipt("Apex Electronics", "ETB");
    receipt.printToConsole(txn);

    const std::string receiptFile = "receipt_1001.txt";
    if (receipt.saveToTextFile(txn, receiptFile)) {
        std::cout << "\nSaved receipt to '" << receiptFile << "'.\n";
    } else {
        std::cout << "\nFailed to save receipt file.\n";
    }

    return 0;
}