#pragma once
#include <unordered_map>
#include <vector>
#include "Product.h"
class ShoppingCart {
    unordered_map<int, int> items; // productId → quantity
public:
    void addProduct(int productId, int qty);
    void removeProduct(int productId);
    void updateQuantity(int productId, int qty);
    const unordered_map<int, int>& getItems() const;
    void clear();
};

