#include "OrderService.h"

 OrderService::OrderService(ProductCatalog* c, cartsevice* cart, InventoryService* inv, Publisher* pub)
        : catalog(c), cartService(cart), inventoryService(inv), publisher(pub) {
    }

    Order* OrderService::placeOrder(int orderId, User* user, unique_ptr<Payment> payment)
    {

        // ---------------- STEP 1 : GET USER CART ----------------

        ShoppingCart* cart = cartService->getcart(user->getusrId()); // Getting The Cart For the selected UserId, And Checking is that cart empty or have some item
        //Base Case: Cart not found || Cart is empty
        if (!cart) {
            cout << "Cart not found\n";
            return nullptr;
        }

        if (cart->getItems().empty()) {
            cout << "Cart is empty\n";
            return nullptr;
        }

        // ---------------- STEP 2 : RESERVE INVENTORY ----------------

        vector<pair<int, int>> reservedItems;
        // Taking Item From the ShoppingCart and putting it inside the reserve and
//		 if it return true it means we got the item else product out of scope , so have to rolleback that product.
        for (const auto& [productId, qty] : cart->getItems()) {
            bool ok = inventoryService->reserve(productId, qty);


            if (!ok) {
                cout << "Product out of stock : "
                    << productId << endl;

                // rollback previous reservations

                for (auto& [pid, q] : reservedItems) {
                    inventoryService->release(pid, q);
                }

                return nullptr;
            }

            reservedItems.push_back({ productId, qty }); //Pushing The item inside map from the cart 
        }
        // ---------------- STEP 3 : CREATE ORDER ----------------

        auto order = make_unique<Order>(orderId, user, OrderStatus::PENDING);

        // ---------------- STEP 4 : CREATE ORDER ITEMS ----------------
        for (const auto& [productId, qty] : cart->getItems()) {
            //selecting productId from the cart and then serching the product inside catelog whose kay should be that product id , else product is not found 
            shared_ptr<Product> product = catalog->getById(productId);

            if (!product) {

                cout << "Product not found in catalog\n";
                // rollback inventory

                for (auto& [pid, q] : reservedItems) {
                    inventoryService->release(pid, q);
                }

                return nullptr;
            }

            auto item = make_unique<OrderItem>(product, qty); // calculating the product price and their quantity 
            order->additemInOrder(std::move(item));
        }
        // ---------------- STEP 5 : CALCULATE TOTAL ----------------

        int totalAmount = order->gettotalprice();
        cout << "Total Amount : " << totalAmount << endl;

        // ---------------- STEP 6 : PAYMENT ----------------
       // Now trying to pay the payment , and if payment fail then realese  the project 
        try {

            payment->Pay(totalAmount);

        }
        catch (...) {

            cout << "Payment Failed\n";

            // rollback inventory

            for (auto& [pid, q] : reservedItems) {
                inventoryService->release(pid, q);
            }

            return nullptr;
        }

        // ---------------- STEP 7 : COMMIT INVENTORY ----------------
       // after payment done , pop out the item from the cart , it means we can completed the order 
        for (auto& [pid, q] : reservedItems) {
            inventoryService->commit(pid, q);
        }
        // ---------------- STEP 8 : CLEAR CART ----------------

        cartService->clearCart(user->getusrId());

        // ---------------- STEP 9 : NOTIFY USER ----------------

        publisher->notifyall("Your order has been placed successfully");

        // ---------------- STEP 10 : STORE ORDER ----------------

        Order* rawPtr = order.get();
        allOrders[orderId] = std::move(order);
        // ---------------- STEP 11 : RETURN ORDER ----------------

        return rawPtr;
    }


