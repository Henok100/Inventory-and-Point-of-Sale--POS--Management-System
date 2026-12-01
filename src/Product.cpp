#include "Product.h"
#include <iomanip>
#include <iostream>

Product::Product(const std::string& id, const std::string& name, double price, int quantity)
    : id(id), name("Unnamed Product"), price(0.01), quantity(0) {
    if (!updateName(name)) {
        this->name = "Unnamed Product";
    }
    if (!updatePrice(price)) {
        this->price = 0.01;
    }
    if (!updateQuantity(quantity)) {
        this->quantity = 0;
    }
}

std::string Product::getID() const {
    return id;
}

std::string Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getQuantity() const {
    return quantity;
}

bool Product::updateName(const std::string& newName) {
    if (newName.empty()) {
        return false;
    }
    name = newName;
    return true;
}

bool Product::updatePrice(double newPrice) {
    if (newPrice <= 0.0) {
        return false;
    }
    price = newPrice;
    return true;
}

bool Product::updateQuantity(int newQuantity) {
    if (newQuantity < 0) {
        return false;
    }
    quantity = newQuantity;
    return true;
}

bool Product::reduceStock(int amount) {
    if (amount <= 0 || amount > quantity) {
        return false;
    }
    quantity -= amount;
    return true;
}

bool Product::increaseStock(int amount) {
    if (amount <= 0) {
        return false;
    }
    quantity += amount;
    return true;
}

void Product::displayInfo() const {
    std::ios_base::fmtflags originalFlags = std::cout.flags();
    std::cout << "ID: " << id
              << " | Name: " << name
              << " | Price: " << std::fixed << std::setprecision(2) << price << " ETB"
              << " | Stock: " << quantity << '\n';
    std::cout.flags(originalFlags);
}