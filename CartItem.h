#ifndef CART_ITEM_H
#define CART_ITEM_H

#include <string>

struct CartItem {
    std::string productId;
    std::string productName;
    double unitPrice = 0.0;
    int quantity = 0;

    double getSubtotal() const {
        return unitPrice * quantity;
    }
};

#endif // CART_ITEM_H