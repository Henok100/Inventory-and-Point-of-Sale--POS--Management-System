#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
private:
    std::string id;
    std::string name;
    double price;
    int quantity;

public:
    // Constructor
    Product(const std::string& id, const std::string& name, double price, int quantity);

    // Getters (marked const because they do not modify the Product)
    std::string getID() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantity() const;

    // Update & validation methods
    bool updateName(const std::string& newName);
    bool updatePrice(double newPrice);
    bool updateQuantity(int newQuantity);

    // Stock adjustment helpers for POS
    bool reduceStock(int amount);
    bool increaseStock(int amount);

    // Display helper
    void displayInfo() const;
};

#endif // PRODUCT_H