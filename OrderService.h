#pragma once
#include "ProductCatalog.h"
#include "cartsevice.h"
#include "InventoryService.h"
#include "Notifier.h"
#include "Order.h"
#include "Payment.h"
#include "User.h"
class OrderService {

    ProductCatalog* catalog;
    cartsevice* cartService;
    InventoryService* inventoryService;
    Publisher* publisher;

    // storing all orders
    unordered_map<int, unique_ptr<Order>> allOrders;

public:

    OrderService(ProductCatalog* c, cartsevice* cart, InventoryService* inv, Publisher* pub);
        

    Order* placeOrder(int orderId, User* user, unique_ptr<Payment> payment);
   
};

