#include "Product.h"

Product::Product(int id, string Pname, string Des, int prc) :Id(id), ProductName(Pname), Description(Des), Price(prc) {}
    int Product:: getproductId()const { return Id; }
    string Product:: getProductName()const { return ProductName; }
    string Product:: getDescription()const { return Description; }
    int Product:: getPrice()const { return Price; }



