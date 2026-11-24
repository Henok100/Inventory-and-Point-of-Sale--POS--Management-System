#include "Inventory.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
    // Converts a string to lowercase for case-insensitive name search
    std::string toLower(const std::string& text) {
        std::string result = text;
        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        return result;
    }
}

Inventory::Inventory(const std::string& filePath)
    : dataFilePath(filePath) {}

int Inventory::findIndexById(const std::string& id) const {
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].getID() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool Inventory::addProduct(const Product& product) {
    // Reject empty IDs or duplicate IDs
    if (product.getID().empty() || findIndexById(product.getID()) != -1) {
        return false;
    }
    products.push_back(product);
    return true;
}

bool Inventory::updateProduct(const std::string& id, const std::string& newName,
                              double newPrice, int newQuantity) {
    Product* item = findProductById(id);
    if (item == nullptr) {
        return false;
    }

    // Validate before applying so we don't leave partial updates on bad input
    if (newName.empty() || newPrice <= 0.0 || newQuantity < 0) {
        return false;
    }

    item->updateName(newName);
    item->updatePrice(newPrice);
    item->updateQuantity(newQuantity);
    return true;
}

bool Inventory::removeProduct(const std::string& id) {
    int index = findIndexById(id);
    if (index == -1) {
        return false;
    }
    products.erase(products.begin() + index);
    return true;
}

Product* Inventory::findProductById(const std::string& id) {
    int index = findIndexById(id);
    if (index == -1) {
        return nullptr;
    }
    return &products[static_cast<size_t>(index)];
}

const Product* Inventory::findProductById(const std::string& id) const {
    int index = findIndexById(id);
    if (index == -1) {
        return nullptr;
    }
    return &products[static_cast<size_t>(index)];
}

std::vector<Product> Inventory::searchByName(const std::string& keyword) const {
    std::vector<Product> matches;
    std::string lowerKey = toLower(keyword);

    for (const Product& item : products) {
        if (toLower(item.getName()).find(lowerKey) != std::string::npos) {
            matches.push_back(item);
        }
    }
    return matches;
}

void Inventory::displayAllProducts() const {
    if (products.empty()) {
        std::cout << "Inventory is currently empty.\n";
        return;
    }
    for (const Product& item : products) {
        item.displayInfo();
    }
}

std::vector<Product> Inventory::getLowStockProducts(int threshold) const {
    std::vector<Product> lowStock;
    for (const Product& item : products) {
        if (item.getQuantity() <= threshold) {
            lowStock.push_back(item);
        }
    }
    return lowStock;
}

double Inventory::calculateTotalStockValue() const {
    double total = 0.0;
    for (const Product& item : products) {
        total += item.getPrice() * item.getQuantity();
    }
    return total;
}

bool Inventory::hasSufficientStock(const std::string& id, int requestedQty) const {
    const Product* item = findProductById(id);
    if (item == nullptr || requestedQty <= 0) {
        return false;
    }
    return item->getQuantity() >= requestedQty;
}

bool Inventory::reduceStock(const std::string& id, int soldQty) {
    Product* item = findProductById(id);
    if (item == nullptr) {
        return false;
    }
    return item->reduceStock(soldQty);
}

bool Inventory::saveToFile() const {
    std::ofstream outFile(dataFilePath);
    if (!outFile.is_open()) {
        return false;
    }

    for (const Product& item : products) {
        outFile << item.getID() << '|'
                << item.getName() << '|'
                << std::fixed << std::setprecision(2) << item.getPrice() << '|'
                << item.getQuantity() << '\n';
    }
    return true;
}

bool Inventory::loadFromFile() {
    std::ifstream inFile(dataFilePath);
    if (!inFile.is_open()) {
        return false;
    }

    std::vector<Product> loadedProducts;
    std::string line;

    while (std::getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string id, name, priceStr, qtyStr;

        if (std::getline(ss, id, '|') &&
            std::getline(ss, name, '|') &&
            std::getline(ss, priceStr, '|') &&
            std::getline(ss, qtyStr)) {
            try {
                double price = std::stod(priceStr);
                int qty = std::stoi(qtyStr);
                Product p(id, name, price, qty);
                if (!id.empty() && !name.empty() && price > 0.0 && qty >= 0) {
                    loadedProducts.push_back(p);
                }
            } catch (...) {
                // Skip malformed lines safely
            }
        }
    }

    products = loadedProducts;
    return true;
}