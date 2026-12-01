#include "Product.h"
#include <iostream>

int main() {
    std::cout << "=== Testing Product Class ===\n\n";

    // 1. Create a valid product and inspect it
    Product keyboard("P001", "Mechanical Keyboard", 1400.0, 5);
    keyboard.displayInfo();

    // 2. Test valid updates
    if (keyboard.updatePrice(1550.0)) {
        std::cout << "Price updated successfully.\n";
    }
    if (keyboard.increaseStock(3)) {
        std::cout << "Stock increased by 3.\n";
    }
    keyboard.displayInfo();

    // 3. Test invalid updates (rules from requirements)
    if (!keyboard.updatePrice(-200.0)) {
        std::cout << "Rejected negative price as expected.\n";
    }
    if (!keyboard.updateQuantity(-5)) {
        std::cout << "Rejected negative quantity as expected.\n";
    }
    if (!keyboard.reduceStock(20)) {
        std::cout << "Rejected over-selling (20 > available stock) as expected.\n";
    }

    // 4. Test a valid stock reduction (simulating a sale)
    if (keyboard.reduceStock(2)) {
        std::cout << "Sold 2 units.\n";
    }
    keyboard.displayInfo();

    return 0;
}