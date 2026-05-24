#pragma once
#include <iostream>
#include <string>
using namespace std;
class Product {
    int Id;
    string ProductName;
    string Description;
    int Price;

public:
    Product(int id, string Pname, string Des, int prc);
    int getproductId()const;
    string getProductName()const;
    string getDescription()const;
    int getPrice()const;


};
