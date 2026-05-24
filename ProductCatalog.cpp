#include "ProductCatalog.h"

    void ProductCatalog:: addProduct(shared_ptr<Product> p) {
        products[p->getproductId()] = p; // productID--->Product
    }


    shared_ptr<Product>ProductCatalog:: getById(int id) {
        if (products.count(id)) return products[id];  //(Returns 1 if the element exists, 0 otherwise )
        return nullptr;
    }
    // Here i am using structured binding instead of calling x.first(key)  and x.second(value)
    vector<shared_ptr<Product>>ProductCatalog:: searchByName(const string& name) { //Searching the product from product list and then returning the vector of product name
        vector<shared_ptr<Product>> result;
        for (auto& [id, p] : products) {
            if (p->getProductName().find(name) != string::npos) {
                result.push_back(p);
            }
        }
        return result;
    }
