#include "Inventory.h"
#include "Product.h"
#include "SalesManager.h"
#include <iostream>

int main() {
    std::cout << "=== Testing SalesManager End-to-End ===\n\n";

    const std::string invFile = "test_pos_inventory.txt";
    const std::string txnFile = "test_pos_transactions.txt";

    // 1. Set up Inventory with sample electronics products
    Inventory inventory(invFile);
    inventory.addProduct(Product("P001", "Mechanical Keyboard", 1550.0, 5));
    inventory.addProduct(Product("P002", "Wireless Mouse", 850.0, 3));
    inventory.addProduct(Product("P003", "USB-C Hub", 2100.0, 4));

    SalesManager sales(inventory, txnFile, "Apex Electronics", "ETB");

    // 2. Test Cart Operations & Stock Guardrails (POS-01, POS-03, POS-09)
    std::cout << "-- Step 1: Cart & Stock Validation --\n";
    std::cout << "Add 2x P001: " << (sales.addItemToCart("P001", 2) ? "OK" : "Failed") << '\n';
    std::cout << "Add 2 more P001 (total 4 <= 5): " << (sales.addItemToCart("P001", 2) ? "OK" : "Failed") << '\n';
    std::cout << "Add 2 more P001 (total 6 > 5): "
              << (sales.addItemToCart("P001", 2) ? "OK" : "Rejected over-stock as expected") << '\n';
    std::cout << "Add 1x P002: " << (sales.addItemToCart("P002", 1) ? "OK" : "Failed") << '\n';
    sales.displayCurrentCart();

    // 3. Test Cancelling a Sale (POS-08) — stock should remain untouched
    std::cout << "\n-- Step 2: Cancel Sale Check --\n";
    sales.cancelSale();
    sales.displayCurrentCart();
    std::cout << "P001 stock after cancelled cart (should still be 5): "
              << inventory.findProductById("P001")->getQuantity() << '\n';

    // 4. Test Completing a Real Sale (POS-04, POS-05, POS-06)
    std::cout << "\n-- Step 3: Complete Sale #1 --\n";
    sales.addItemToCart("P001", 2); // 2 x 1550 = 3100.00
    sales.addItemToCart("P002", 1); // 1 x 850  = 850.00
    if (sales.completeSale(true, "receipt_test_1001.txt")) {
        std::cout << "Sale #1 completed successfully!\n";
        inventory.saveToFile();
    }

    // Verify stock was automatically deducted
    std::cout << "\n-- Inventory Stock After Sale #1 --\n";
    inventory.displayAllProducts();

    // 5. Complete a Second Sale & Verify Historical Integrity After Product Deletion
    std::cout << "\n-- Step 4: Complete Sale #2 & Delete Product Rule --\n";
    sales.addItemToCart("P003", 1); // 1 x 2100 = 2100.00
    sales.completeSale(false);      // Complete without reprinting full receipt

    // Delete P002 from inventory and verify transaction history still keeps it intact
    inventory.removeProduct("P002");
    std::cout << "Removed P002 from Inventory.\n";

    // 6. Test Transaction Reload & Sales Report (POS-06, POS-07)
    std::cout << "\n-- Step 5: Reload Transactions & Sales Report --\n";
    SalesManager reloadedSales(inventory, txnFile, "Apex Electronics", "ETB");
    if (reloadedSales.loadTransactionsFromFile()) {
        reloadedSales.displayTransactionHistory();
        reloadedSales.generateSalesReport("2020-01-01", "2030-12-31");
    } else {
        std::cout << "Failed to reload transactions.\n";
    }

    return 0;
}