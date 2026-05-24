#pragma once
#include "Product.h"
#include <memory>
using namespace std;
class OrderItem {
    shared_ptr<Product>p;
    int pQty;
public:
    OrderItem(shared_ptr<Product> p1, int qty);
    int getItemPrice()const;

};