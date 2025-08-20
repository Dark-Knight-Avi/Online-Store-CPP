#include "products.h"

int main() {

    Product p1(1, "Samsung S24", "Phone", 700000.0, 3, "Very nice phone");
    std::cout << "Before Selling" << std::endl;
    p1.display();
    std::cout << "After Selling" << std::endl;
    p1.reduceStock(1);
    p1.display();
    return 0;
}