#include "Order.h"

  
Order::Order(int ord, User* U1, OrderStatus s1) :orderID(ord), user(U1), status(s1) {}
    void Order::additemInOrder(unique_ptr<OrderItem>itms) {
        items.push_back(std::move(itms));
    }
    int Order:: gettotalprice()const {
        int total = 0;
        for (auto& x : items) {
            total += x->getItemPrice();
        }
        return total;
    }
