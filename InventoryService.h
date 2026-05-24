#pragma once
#include <unordered_map>
#include <mutex>    
#include "Product.h"
#include "Order.h"


class InventoryService {
    struct stock {
        int available = 0;
        int reserved = 0;
    };
    unordered_map<int, stock>inventory;
    unordered_map<int, mutex> locks; // 
public:
    void addstock(int productId, int qty);
    bool reserve(int productId, int qty);

    void commit(int productId, int qty);

    void release(int productId, int qty);


};
