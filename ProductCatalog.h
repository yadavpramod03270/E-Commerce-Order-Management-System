#pragma once
#include "Product.h"
#include <unordered_map>

class ProductCatalog {
    unordered_map<int, shared_ptr<Product>> products; // productId → product
public:
    void addProduct(shared_ptr<Product> p);
    shared_ptr<Product> getById(int id);    
    vector<shared_ptr<Product>> searchByName(const string& name);
};
