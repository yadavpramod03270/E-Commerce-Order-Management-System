#pragma once
#include <unordered_map>
#include <memory>
#include "ShoppingCart.h"

class cartsevice {
    unordered_map<int, unique_ptr<ShoppingCart>>carts; //userid----->cart 
public:
    void addtocart(int userId, int productId, int qty);

    void removeFromCart(int userId, int productId);
    void clearCart(int userId);
    ShoppingCart* getcart(int userId);

};