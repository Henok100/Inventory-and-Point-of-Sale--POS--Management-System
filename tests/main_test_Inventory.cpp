#include "Inventory.h"
#include "Product.h"
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Testing Inventory Class ===\n\n";

    const std::string testFile = "test_inventory.txt";
    Inventory inv(testFile);

    // 1. Add products (including testing duplicate ID rejection)
    std::cout << "-- Adding Products --\n";
    std::cout << "Add P001 (Keyboard): "
              << (inv.addProduct(Product("P001", "Mechanical Keyboard", 1550.0, 6)) ? "OK" : "Failed") << '\n';
    std::cout << "Add P002 (Mouse): "
              << (inv.addProduct(Product("P002", "Wireless Mouse", 850.0, 2)) ? "OK" : "Failed") << '\n';
    std::cout << "Add P003 (USB-C Hub): "
              << (inv.addProduct(Product("P003", "USB-C Hub", 2100.0, 10)) ? "OK" : "Failed") << '\n';
    std::cout << "Add P004 (Wired Mouse): "
              << (inv.addProduct(Product("P004", "Wired Mouse", 2150.0, 1)) ? "OK" : "Failed") << '\n';
    std::cout << "Add duplicate P001: "
              << (inv.addProduct(Product("P001", "Duplicate Item", 500.0, 3)) ? "OK" : "Rejected as expected") << '\n';

    std::cout << "\n-- All Products --\n";
    inv.displayAllProducts();

    // 2. Search by ID and by name keyword
    std::cout << "\n-- Search Tests --\n";
    Product* found = inv.findProductById("P002");
    if (found != nullptr) {
        std::cout << "Found by ID P002: ";
        found->displayInfo();
    }

    std::vector<Product> mouseMatches = inv.searchByName("mouse");
    std::cout << "Name search for 'mouse' returned " << mouseMatches.size() << " item(s).\n";

    // 3. Update & stock check/reduction
    std::cout << "\n-- Update & Stock Tests --\n";
    std::cout << "Update P003 price/qty: "
              << (inv.updateProduct("P003", "USB-C Hub 7-in-1", 2250.0, 8) ? "OK" : "Failed") << '\n';
    std::cout << "Has stock for 3x P002 (only 2 in stock): "
              << (inv.hasSufficientStock("P002", 3) ? "Yes" : "No (expected)") << '\n';
    std::cout << "Reduce P001 stock by 2: "
              << (inv.reduceStock("P001", 2) ? "OK" : "Failed") << '\n';

    // 4. Low stock & total value
    std::vector<Product> lowStock = inv.getLowStockProducts(3);
    std::cout << "Low stock items (<= 3): " << lowStock.size() << '\n';
    for (const Product& item : lowStock) {
        std::cout << "  - " << item.getName() << " (Qty: " << item.getQuantity() << ")\n";
    }

    std::cout << "Total inventory value: "
              << std::fixed << std::setprecision(2) << inv.calculateTotalStockValue() << " ETB\n";

    // 5. Save to file & load into a brand-new Inventory object
    std::cout << "\n-- File Persistence Test --\n";
    if (inv.saveToFile()) {
        std::cout << "Saved inventory to '" << testFile << "'.\n";
    } else {
        std::cout << "Failed to save inventory.\n";
    }

    Inventory loadedInv(testFile);
    if (loadedInv.loadFromFile()) {
        std::cout << "Loaded into new Inventory instance:\n";
        loadedInv.displayAllProducts();
    } else {
        std::cout << "Failed to load inventory.\n";
    }

    // 6. Remove a product
    std::cout << "\n-- Remove Product Test --\n";
    std::cout << "Remove P002: " << (loadedInv.removeProduct("P002") ? "OK" : "Failed") << '\n';
    std::cout << "Remove P002 again: " << (loadedInv.removeProduct("P002") ? "OK" : "Not found (expected)") << '\n';
    loadedInv.displayAllProducts();

    return 0;
}