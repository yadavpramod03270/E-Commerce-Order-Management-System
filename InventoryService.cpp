#include "InventoryService.h"


/*===================================================================================================
INVENTORY:(InventoryService = quantity management)
Invetory is used for tracking the availability of the product ,
and after selecting that product , it should be shown as a reserved .
===================================================================================================
Inventory Service Operation:
1. ADDSTOCK:  Adding The Stock Quantity into the Availability .
===================================================================================================
2. RESERVE: Locking the product so that multiple object can not Reserve the same product ,
   and it performing the simple operation like : select the project and add it inside reserve section ,
   and decrease the quantity from availability .
======================================================================================================
3. RELEASE: It is maintain the stock if payment fail or any reason for order fail ,
   it will release the product and addback inside availability and pop out from Reserve.
===================================================================================================
4. COMMIT:You remove it from "Reserved" because the sale is complete.
   The stock is now gone from your system entirely.
   ===================================================================================================*/

   
    void InventoryService:: addstock(int productId, int qty) {
        lock_guard<mutex>lock(locks[productId]);
        inventory[productId].available += qty;

    }
    bool InventoryService:: reserve(int productId, int qty) {
        lock_guard<mutex> lock(locks[productId]);

        auto& stock = inventory[productId];
        if (stock.available >= qty) {
            stock.available -= qty;
            stock.reserved += qty;
            return true;
        }
        return false;
    }

    void InventoryService:: commit(int productId, int qty) {
        lock_guard<mutex> lock(locks[productId]);
        inventory[productId].reserved -= qty;
    }

    void InventoryService:: release(int productId, int qty) {
        lock_guard<mutex> lock(locks[productId]);
        inventory[productId].reserved -= qty;
        inventory[productId].available += qty;
    }



