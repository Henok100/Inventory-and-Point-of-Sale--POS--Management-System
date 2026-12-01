#ifndef INVENTORY_H
#define INVENTORY_H

#include "Product.h"
#include <string>
#include <vector>

class Inventory {
private:
    std::vector<Product> products;
    std::string dataFilePath;

    // Helper to find index in products vector (-1 if not found)
    int findIndexById(const std::string& id) const;

public:
    // Constructor with default file path
    explicit Inventory(const std::string& filePath = "inventory.txt");

    // Core inventory management (INV-01 to INV-03)
    bool addProduct(const Product& product);
    bool updateProduct(const std::string& id, const std::string& newName, double newPrice, int newQuantity);
    bool removeProduct(const std::string& id);

    // Lookup, display & reporting (INV-04 to INV-06, INV-08)
    Product* findProductById(const std::string& id);
    const Product* findProductById(const std::string& id) const;
    std::vector<Product> searchByName(const std::string& keyword) const;
    void displayAllProducts() const;
    std::vector<Product> getLowStockProducts(int threshold) const;
    double calculateTotalStockValue() const;

    // POS coordination helpers (POS-03, POS-04)
    bool hasSufficientStock(const std::string& id, int requestedQty) const;
    bool reduceStock(const std::string& id, int soldQty);

    // Persistence (INV-07)
    bool saveToFile() const;
    bool loadFromFile();
};

#endif // INVENTORY_H