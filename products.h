#ifndef PRODUCTS_H
#define PRODUCTS_H

#include <iostream>
#include <map>
#include <vector>
#include <set>
#include <string>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <fstream>

class Product {
    private:
        int id;
        std::string name;
        std::string category;
        double price;
        int stock;
        std::string description;

    public:
        Product();
        
        Product(int id, const std::string& name, const std::string& category, 
                double price, int stock, const std::string& desc = "");
        
        // Getters
        int getId() const;
        std::string getName() const;
        std::string getCategory() const;
        double getPrice() const;
        int getStock() const;
        std::string getDescription() const;

        // Setters
        void setPrice(double newPrice);
        void setStock(int newStock);
        bool reduceStock(int quantity);
        void display() const;
};

#endif