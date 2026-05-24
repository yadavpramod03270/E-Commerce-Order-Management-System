#include "cartsevice.h"

    void cartsevice:: addtocart(int userId, int productId, int qty) {
        if (!carts[userId]) {
            carts[userId] = make_unique<ShoppingCart>();

        }
        carts[userId]->addProduct(productId, qty);

    }

    void cartsevice:: removeFromCart(int userId, int productId) {
        if (carts.count(userId)) {
            carts[userId]->removeProduct(productId);
        }
    }
    void cartsevice:: clearCart(int userId) {
        if (carts.count(userId)) {
            carts[userId]->clear();
        }
    }
    ShoppingCart* cartsevice:: getcart(int userId) {
        if (carts.count(userId)) {
            return carts[userId].get();
        }
        return nullptr;
    }

