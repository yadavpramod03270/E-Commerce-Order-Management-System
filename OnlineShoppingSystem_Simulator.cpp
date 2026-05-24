#include "OrderService.h"
#include <iostream>
int main() {


    // ---------------- PAYMENT METHOD ----------------
    auto payment1 = PaymentFactory::CreatePayment(PaymentType::UPI);
    // ---------------- CREATE USER ----------------

    User user1(1, "Pramod", "pramod@gmail.com", payment1->hash);

    // ---------------- CREATE PRODUCTS ----------------

    auto p1 = make_shared<Product>(101, "Laptop", "Gaming Laptop", 80000);

    auto p2 = make_shared<Product>(102, "Mouse", "Wireless Mouse", 2000);

    // ---------------- PRODUCT CATALOG ----------------

    ProductCatalog catalog;
    catalog.addProduct(p1);
    catalog.addProduct(p2);



    // ---------------- INVENTORY ----------------

    InventoryService inventory;
    inventory.addstock(101, 10);
    inventory.addstock(102, 20);



    // ---------------- CART SERVICE ----------------

    cartsevice cartService;
    cartService.addtocart(user1.getusrId(), 101, 1);

    cartService.addtocart(user1.getusrId(), 102, 2);

    // ---------------- NOTIFICATION SYSTEM ----------------

    Publisher publisher;
    auto sub = make_unique<subscriber>();
    publisher.addsubscriber(std::move(sub));

    // ---------------- ORDER SERVICE ----------------

    OrderService orderService(&catalog, &cartService, &inventory, &publisher);

    // ---------------- PLACE ORDER ----------------

    Order* order = orderService.placeOrder(5001, &user1, std::move(payment1));

    // ---------------- FINAL OUTPUT ----------------

    if (order) {
        cout << "\nOrder placed successfully\n";
        cout << "Total Price : "
            << order->gettotalprice()
            << endl;
    }
    else {

        cout << "\nOrder placement failed\n";
    }

    return 0;
}
