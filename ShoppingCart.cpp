#include "ShoppingCart.h"

    void ShoppingCart:: addProduct(int productId, int qty) {
        if (qty <= 0) return;
        items[productId] += qty;
    }


    void ShoppingCart:: removeProduct(int productId) {
        items.erase(productId);
    }

    void ShoppingCart:: updateQuantity(int productId, int qty) {
        if (qty <= 0) items.erase(productId);
        else items[productId] = qty;
    }

    const unordered_map<int, int>& ShoppingCart::getItems() const {
        return items;
    }

    void  ShoppingCart::clear() {
        items.clear();
    }

