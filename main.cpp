#include "Inventory.h"
#include "Product.h"
#include "SalesManager.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

int readInt(const std::string& prompt) {
    int value = 0;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (value >= 0) {
                return value;
            }

            std::cout << "Invalid input. Please enter a non-negative integer.\n";
        }
        else {
            std::cout << "Invalid input. Please enter a whole number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

double readDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input. Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}

void printMainMenu() {
    std::cout << "\n========================================\n"
              << "   INVENTORY & POS MANAGEMENT SYSTEM\n"
              << "========================================\n"
              << "1. Add New Product\n"
              << "2. View All Products\n"
              << "3. Search Product (by ID or Name)\n"
              << "4. Update Product\n"
              << "5. Remove Product\n"
              << "6. Low-Stock Alert & Stock Value Summary\n"
              << "7. Add Item to Current Sale Cart\n"
              << "8. View Current Cart / Remove Cart Item\n"
              << "9. Complete Sale & Generate Receipt\n"
              << "10. Cancel Current Sale\n"
              << "11. View Transaction History\n"
              << "12. Generate Sales Report (Date Range)\n"
              << "0. Save & Exit\n"
              << "========================================\n";
}

} // namespace

int main() {
    const std::string inventoryFile = "inventory.txt";
    const std::string transactionsFile = "transactions.txt";

    Inventory inventory(inventoryFile);
    SalesManager salesManager(inventory, transactionsFile, "Electronics Shop", "ETB");

    // Load saved data on startup if files exist
    if (inventory.loadFromFile()) {
        std::cout << "Loaded existing inventory from '" << inventoryFile << "'.\n";
    } else {
        std::cout << "Starting with a fresh inventory.\n";
    }

    if (salesManager.loadTransactionsFromFile()) {
        std::cout << "Loaded existing transaction history from '" << transactionsFile << "'.\n";
    }

    bool running = true;
    while (running) {
        printMainMenu();
        int choice = readInt("Select an option: ");

        switch (choice) {
            case 1: {
                std::string id = readLine("Enter Product ID (e.g., P001): ");
                std::string name = readLine("Enter Product Name: ");
                double price = readDouble("Enter Price (ETB): ");
                int qty = readInt("Enter Initial Quantity: ");

                Product newProduct(id, name, price, qty);
                if (price > 0.0 && qty >= 0 && inventory.addProduct(newProduct)) {
                    std::cout << "Product added successfully.\n";
                } else {
                    std::cout << "Could not add product. Check that ID is unique/non-empty, "
                              << "name is not empty, price > 0, and quantity >= 0.\n";
                }
                break;
            }
            case 2: {
                std::cout << "\n--- All Registered Products ---\n";
                inventory.displayAllProducts();
                break;
            }
            case 3: {
                    while (true) {
                        std::cout << "Search by:\n1. Product ID\n2. Name Keyword\n0. Return to Main Menu\n";
                        int mode = readInt("Choose search type: ");
                        if (mode == 1) {
                            std::string id = readLine("Enter Product ID: ");
                            Product* p = inventory.findProductById(id);
                            if (p != nullptr) {
                                p->displayInfo();
                            } else {
                                std::cout << "Product not found.\n";
                            }
                            // break;
                        } else if (mode == 2) {
                            std::string keyword = readLine("Enter name keyword: ");
                            std::vector<Product> matches = inventory.searchByName(keyword);
                            if (matches.empty()) {
                                std::cout << "No matching products found.\n";
                            } else {
                                for (const Product& p : matches) {
                                    p.displayInfo();
                                }
                            }
                            // break;
                        } else if(mode == 0) {
                            std::cout << "Returning to main menu.\n";
                            break;
                        } else {
                            std::cout << "Invalid search option.\n";
                        }
                                    }
                break;
        }
            case 4: {
                std::string id = readLine("Enter Product ID to update: ");
                std::string newName = readLine("Enter New Name: ");
                double newPrice = readDouble("Enter New Price (ETB): ");
                int newQty = readInt("Enter New Quantity: ");

                if (inventory.updateProduct(id, newName, newPrice, newQty)) {
                    std::cout << "Product updated successfully.\n";
                } else {
                    std::cout << "Update failed. Verify Product ID exists and values are valid.\n";
                }
                break;
            }
            case 5: {
                std::string id = readLine("Enter Product ID to remove: ");
                if (inventory.removeProduct(id)) {
                    std::cout << "Product removed from inventory.\n";
                } else {
                    std::cout << "Product ID not found.\n";
                }
                break;
            }
            case 6: {
                int threshold = readInt("Enter low-stock threshold (e.g., 3): ");
                std::vector<Product> lowStock = inventory.getLowStockProducts(threshold);
                std::cout << "\n--- Low-Stock Products (<= " << threshold << ") ---\n";
                if (lowStock.empty()) {
                    std::cout << "No products at or below threshold.\n";
                } else {
                    for (const Product& p : lowStock) {
                        p.displayInfo();
                    }
                }
                std::cout << "Total Inventory Stock Value: "
                          << inventory.calculateTotalStockValue() << " ETB\n";
                break;
            }
            case 7: {
                while (true) {
                std::string id = readLine("Enter Product ID to add to cart: ");
                int qty = readInt("Enter quantity: ");
                if (salesManager.addItemToCart(id, qty)) {
                    std::cout << "Added to current cart.\n";
                    salesManager.displayCurrentCart();
                std::string ans = readLine("Do you want to add another item? (y/n): ");
                if (ans.empty() || (ans[0] != 'y' && ans[0] != 'Y')) {
                        break;
                    }
                } else {
                    std::cout << "Could not add item. Check ID, quantity (> 0), and available stock.\n";
                }
            }
                break;
            }
            case 8: {
                salesManager.displayCurrentCart();
                std::string removeChoice = readLine("Remove an item from cart? (y/n): ");
                if (!removeChoice.empty() && (removeChoice[0] == 'y' || removeChoice[0] == 'Y')) {
                    std::string id = readLine("Enter Product ID to remove from cart: ");
                    int qty = readInt("Enter quantity to remove: ");
                    if (salesManager.removeItemFromCart(id, qty)) {
                        std::cout << "Item removed from cart.\n";
                    } else {
                        std::cout << "Item not found in cart.\n";
                    }
                }
                break;
            }
            case 9: {
                std::string saveFile = readLine("Save receipt to text file? Enter filename or press Enter to skip: ");
                if (salesManager.completeSale(true, saveFile)) {
                    inventory.saveToFile();
                    std::cout << "Sale completed and inventory saved.\n";
                } else {
                    std::cout << "Checkout failed. Make sure your cart is not empty and stock is available.\n";
                }
                break;
            }
            case 10: {
                salesManager.cancelSale();
                std::cout << "Current sale cancelled. Cart is now empty.\n";
                break;
            }
            case 11: {
                salesManager.displayTransactionHistory();
                break;
            }
            case 12: {
                std::string startDate = readLine("Enter Start Date (YYYY-MM-DD): ");
                std::string endDate = readLine("Enter End Date (YYYY-MM-DD): ");
                salesManager.generateSalesReport(startDate, endDate);
                break;
            }
            case 0: {
                inventory.saveToFile();
                salesManager.saveTransactionsToFile();
                std::cout << "Data saved. Goodbye!\n";
                running = false;
                break;
            }
            default:
                std::cout << "Unknown option. Please choose from the menu.\n";
                break;
        }
    }

    return 0;
}