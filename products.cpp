#include "products.h"

Product::Product() : id(0), price(0.0), stock(0) {}
Product::Product(int id, const std::string& name, const std::string& category, 
        double price, int stock, const std::string& desc)
    : id(id), name(name), category(category), price(price), 
        stock(stock), description(desc) {}

// Getters
int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
std::string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }
std::string Product::getDescription() const { return description; }

//Setters
void Product::setPrice(double newPrice) { 
    if (newPrice >= 0) price = newPrice; 
}

void Product::setStock(int newStock) { 
    if (newStock >= 0) stock = newStock; 
}

bool Product::reduceStock(int quantity) {
    if (stock >= quantity) {
        stock -= quantity;
        return true;
    }
    return false;
}

void Product::display() const {
    std::cout << id << "\t" << name << "\t" << category << "\tRs." << price << "\t" << stock << std::endl; 
}