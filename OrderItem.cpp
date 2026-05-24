#include "OrderItem.h"

OrderItem::OrderItem(shared_ptr<Product> p1, int qty) : p(p1), pQty(qty) {}
    int OrderItem:: getItemPrice()const {
        return p->getPrice() * pQty;
    }

