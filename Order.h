#pragma once
#include "User.h"
#include "OrderItem.h"
#include "Comman.h"
#include <vector>
#include <memory>
using namespace std;
class Order {
    int orderID;
    User* user;
    vector<unique_ptr<OrderItem>>items;
    int TotalAmount;
    OrderStatus status;
public:
    Order(int ord, User* U1, OrderStatus s1);
    void additemInOrder(unique_ptr<OrderItem>itms);
    int gettotalprice()const;
};