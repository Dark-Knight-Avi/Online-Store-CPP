#include <iostream>
#include <map>
#include <vector>
#include <set>
#include <string>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <fstream>

// Forward declarations
class Product;
class Cart;
class User;

    // Product class with OOP design principles
    class Product {
    private:
        int id;
        std::string name;
        std::string category;
        double price;
        int stock;
        std::string description;

    public:
        // Constructors
        Product() : id(0), price(0.0), stock(0) {}
        
        Product(int id, const std::string& name, const std::string& category, 
                double price, int stock, const std::string& desc = "")
            : id(id), name(name), category(category), price(price), 
            stock(stock), description(desc) {}

        // Getters (const methods for better design)
        int getId() const { return id; }
        std::string getName() const { return name; }
        std::string getCategory() const { return category; }
        double getPrice() const { return price; }
        int getStock() const { return stock; }
        std::string getDescription() const { return description; }

        // Setters with validation
        void setPrice(double newPrice) { 
            if (newPrice >= 0) price = newPrice; 
        }
        
        void setStock(int newStock) { 
            if (newStock >= 0) stock = newStock; 
        }
        
        bool reduceStock(int quantity) {
            if (stock >= quantity) {
                stock -= quantity;
                return true;
            }
            return false;
        }

        // Display method
        void display() const {
            std::cout << std::left << std::setw(5) << id 
                    << std::setw(20) << name 
                    << std::setw(15) << category 
                    << "$" << std::setw(8) << std::fixed << std::setprecision(2) << price
                    << std::setw(8) << stock << std::endl;
        }

    };

// Cart Item structure
struct CartItem {
    Product product;
    int quantity;
    
    CartItem(const Product& p, int q) : product(p), quantity(q) {}
    
    double getTotalPrice() const {
        return product.getPrice() * quantity;
    }
};

// User class for better OOP design
class User {
private:
    std::string username;
    std::string email;
    std::vector<int> orderHistory; // Store order IDs

public:
    User() = default;
    User(const std::string& user, const std::string& mail) 
        : username(user), email(mail) {}

    std::string getUsername() const { return username; }
    std::string getEmail() const { return email; }
    
    void addOrderToHistory(int orderId) {
        orderHistory.push_back(orderId);
    }
    
    void displayOrderHistory() const {
        std::cout << "Order History for " << username << ": ";
        for (int orderId : orderHistory) {
            std::cout << orderId << " ";
        }
        std::cout << std::endl;
    }
};

// Cart class with STL container optimization
class Cart {
private:
    std::map<int, CartItem> items; // O(log n) lookup using product ID as key
    std::string userId;

public:
    Cart() = default;
    Cart(const std::string& user) : userId(user) {}

    // Add item to cart - O(log n) complexity
    bool addItem(const Product& product, int quantity) {
        if (quantity <= 0 || quantity > product.getStock()) {
            std::cout << "Invalid quantity or insufficient stock!" << std::endl;
            return false;
        }

        auto it = items.find(product.getId());
        if (it != items.end()) {
            // Item already exists, update quantity
            int newQuantity = it->second.quantity + quantity;
            if (newQuantity <= product.getStock()) {
                it->second.quantity = newQuantity;
                std::cout << "Updated quantity for " << product.getName() << std::endl;
            } else {
                std::cout << "Cannot add more items. Stock limit exceeded!" << std::endl;
                return false;
            }
        } else {
            // New item
            items.emplace(product.getId(), CartItem(product, quantity));
            std::cout << "Added " << product.getName() << " to cart" << std::endl;
        }
        return true;
    }

    // Remove item from cart - O(log n) complexity
    bool removeItem(int productId) {
        auto it = items.find(productId);
        if (it != items.end()) {
            std::cout << "Removed " << it->second.product.getName() << " from cart" << std::endl;
            items.erase(it);
            return true;
        }
        std::cout << "Item not found in cart!" << std::endl;
        return false;
    }

    // Update item quantity - O(log n) complexity
    bool updateQuantity(int productId, int newQuantity) {
        auto it = items.find(productId);
        if (it != items.end() && newQuantity > 0) {
            if (newQuantity <= it->second.product.getStock()) {
                it->second.quantity = newQuantity;
                std::cout << "Updated quantity for " << it->second.product.getName() << std::endl;
                return true;
            } else {
                std::cout << "Insufficient stock!" << std::endl;
            }
        }
        return false;
    }

    // Calculate total - O(n) where n is cart items
    double calculateTotal() const {
        double total = 0.0;
        for (const auto& pair : items) {
            total += pair.second.getTotalPrice();
        }
        return total;
    }

    // Display cart contents
    void displayCart() const {
        if (items.empty()) {
            std::cout << "Cart is empty!" << std::endl;
            return;
        }

        std::cout << "\n=== CART CONTENTS ===" << std::endl;
        std::cout << std::left << std::setw(5) << "ID" << std::setw(20) << "Product" 
                  << std::setw(10) << "Price" << std::setw(8) << "Qty" 
                  << std::setw(10) << "Total" << std::endl;
        std::cout << std::string(53, '-') << std::endl;

        for (const auto& pair : items) {
            const CartItem& item = pair.second;
            std::cout << std::left << std::setw(5) << item.product.getId()
                      << std::setw(20) << item.product.getName()
                      << "$" << std::setw(9) << std::fixed << std::setprecision(2) 
                      << item.product.getPrice()
                      << std::setw(8) << item.quantity
                      << "$" << std::setw(9) << item.getTotalPrice() << std::endl;
        }
        std::cout << std::string(53, '-') << std::endl;
        std::cout << "Total: $" << std::fixed << std::setprecision(2) << calculateTotal() << std::endl;
    }

    // Get items for checkout
    const std::map<int, CartItem>& getItems() const { return items; }
    
    void clearCart() { items.clear(); }
    
    bool isEmpty() const { return items.empty(); }
};

// Order class for transaction handling
class Order {
private:
    static int nextOrderId;
    int orderId;
    std::string userId;
    std::vector<CartItem> items;
    double totalAmount;
    std::string orderDate;

public:
    Order(const std::string& user, const std::map<int, CartItem>& cartItems) 
        : orderId(++nextOrderId), userId(user), totalAmount(0.0) {
        
        // Copy cart items to order
        for (const auto& pair : cartItems) {
            items.push_back(pair.second);
            totalAmount += pair.second.getTotalPrice();
        }
        
        // Set current timestamp (simplified)
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        orderDate = std::ctime(&time_t);
        orderDate.pop_back(); // Remove newline
    }

    int getOrderId() const { return orderId; }
    double getTotalAmount() const { return totalAmount; }
    std::string getUserId() const { return userId; }

    void displayOrder() const {
        std::cout << "\n=== ORDER CONFIRMATION ===" << std::endl;
        std::cout << "Order ID: " << orderId << std::endl;
        std::cout << "User: " << userId << std::endl;
        std::cout << "Date: " << orderDate << std::endl;
        std::cout << "\nItems:" << std::endl;
        
        for (const auto& item : items) {
            std::cout << "- " << item.product.getName() 
                      << " x" << item.quantity 
                      << " = $" << std::fixed << std::setprecision(2) 
                      << item.getTotalPrice() << std::endl;
        }
        
        std::cout << "\nTotal Amount: $" << std::fixed << std::setprecision(2) 
                  << totalAmount << std::endl;
        std::cout << "=========================" << std::endl;
    }
};

int Order::nextOrderId = 0;

// Main OnlineStore class - Facade pattern for better design
class OnlineStore {
private:
    std::map<int, Product> products;          // O(log n) product lookup
    std::map<std::string, User> users;        // O(log n) user lookup
    std::map<std::string, Cart> userCarts;    // O(log n) cart lookup
    std::vector<Order> orderHistory;          // Order storage
    std::set<std::string> categories;         // Unique categories
    
public:
    OnlineStore() {
        initializeProducts();
    }

    // Initialize with sample products
    void initializeProducts() {
        addProduct(Product(101, "Laptop", "Electronics", 999.99, 10, "High-performance laptop"));
        addProduct(Product(102, "Mouse", "Electronics", 29.99, 50, "Wireless mouse"));
        addProduct(Product(103, "Keyboard", "Electronics", 79.99, 25, "Mechanical keyboard"));
        addProduct(Product(201, "T-Shirt", "Clothing", 19.99, 100, "Cotton t-shirt"));
        addProduct(Product(202, "Jeans", "Clothing", 59.99, 30, "Denim jeans"));
        addProduct(Product(301, "Book", "Education", 24.99, 75, "Programming book"));
        addProduct(Product(302, "Notebook", "Education", 9.99, 200, "Spiral notebook"));
    }

    // Add product - O(log n) complexity
    void addProduct(const Product& product) {
        products[product.getId()] = product;
        categories.insert(product.getCategory());
    }

    // Product lookup with optimization - O(log n) vs O(n) naive approach
    Product* findProduct(int id) {
        auto it = products.find(id);
        return (it != products.end()) ? &it->second : nullptr;
    }

    // Search products by category - optimized using map iteration
    std::vector<Product> searchByCategory(const std::string& category) {
        std::vector<Product> results;
        for (const auto& pair : products) {
            if (pair.second.getCategory() == category) {
                results.push_back(pair.second);
            }
        }
        return results;
    }

    // Search products by name (partial match)
    std::vector<Product> searchByName(const std::string& name) {
        std::vector<Product> results;
        for (const auto& pair : products) {
            std::string productName = pair.second.getName();
            std::transform(productName.begin(), productName.end(), productName.begin(), ::tolower);
            std::string searchName = name;
            std::transform(searchName.begin(), searchName.end(), searchName.begin(), ::tolower);
            
            if (productName.find(searchName) != std::string::npos) {
                results.push_back(pair.second);
            }
        }
        return results;
    }

    // User management
    void registerUser(const std::string& username, const std::string& email) {
        users[username] = User(username, email);
        userCarts[username] = Cart(username);
        std::cout << "User " << username << " registered successfully!" << std::endl;
    }

    bool loginUser(const std::string& username) {
        auto it = users.find(username);
        if (it != users.end()) {
            std::cout << "Welcome back, " << username << "!" << std::endl;
            return true;
        }
        std::cout << "User not found! Please register first." << std::endl;
        return false;
    }

    // Cart operations
    Cart* getUserCart(const std::string& username) {
        auto it = userCarts.find(username);
        return (it != userCarts.end()) ? &it->second : nullptr;
    }

    // Transaction handling with stock management
    bool processCheckout(const std::string& username) {
        Cart* cart = getUserCart(username);
        if (!cart || cart->isEmpty()) {
            std::cout << "Cart is empty!" << std::endl;
            return false;
        }

        // Validate stock and reserve items
        std::vector<std::pair<int, int>> stockReductions; // productId, quantity
        
        for (const auto& pair : cart->getItems()) {
            int productId = pair.first;
            int quantity = pair.second.quantity;
            
            Product* product = findProduct(productId);
            if (!product || !product->reduceStock(quantity)) {
                // Rollback previous reductions
                for (auto& reduction : stockReductions) {
                    Product* p = findProduct(reduction.first);
                    if (p) {
                        p->setStock(p->getStock() + reduction.second);
                    }
                }
                std::cout << "Transaction failed: Insufficient stock for " 
                          << (product ? product->getName() : "unknown product") << std::endl;
                return false;
            }
            stockReductions.push_back({productId, quantity});
        }

        // Create order
        Order order(username, cart->getItems());
        orderHistory.push_back(order);
        
        // Update user order history
        auto userIt = users.find(username);
        if (userIt != users.end()) {
            userIt->second.addOrderToHistory(order.getOrderId());
        }

        // Display order confirmation
        order.displayOrder();
        
        // Clear cart
        cart->clearCart();
        
        std::cout << "Transaction completed successfully!" << std::endl;
        return true;
    }

    // Performance comparison demo
    void demonstratePerformanceOptimization() {
        std::cout << "\n=== PERFORMANCE OPTIMIZATION DEMO ===" << std::endl;
        
        // Add many products for testing
        for (int i = 1000; i < 2000; i++) {
            addProduct(Product(i, "Product" + std::to_string(i), "Test", 10.0, 5));
        }

        auto start = std::chrono::high_resolution_clock::now();
        
        // Optimized search using map - O(log n)
        for (int i = 0; i < 1000; i++) {
            findProduct(1500);
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto optimizedTime = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

        std::cout << "Optimized search (map-based): " << optimizedTime.count() << " microseconds" << std::endl;
        
        // Naive approach simulation - O(n)
        start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < 1000; i++) {
            // Simulate linear search
            bool found = false;
            for (const auto& pair : products) {
                if (pair.first == 1500) {
                    found = true;
                    break;
                }
            }
        }
        end = std::chrono::high_resolution_clock::now();
        auto naiveTime = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

        std::cout << "Naive search simulation (linear): " << naiveTime.count() << " microseconds" << std::endl;
        std::cout << "Performance improvement: " << (double)naiveTime.count() / optimizedTime.count() << "x faster" << std::endl;
    }

    // Display methods
    void displayAllProducts() const {
        std::cout << "\n=== PRODUCT CATALOG ===" << std::endl;
        std::cout << std::left << std::setw(5) << "ID" << std::setw(20) << "Name" 
                  << std::setw(15) << "Category" << std::setw(10) << "Price" 
                  << std::setw(8) << "Stock" << std::endl;
        std::cout << std::string(58, '=') << std::endl;
        
        for (const auto& pair : products) {
            pair.second.display();
        }
    }

    void displayCategories() const {
        std::cout << "\nAvailable categories: ";
        for (const auto& category : categories) {
            std::cout << category << " ";
        }
        std::cout << std::endl;
    }

    void displayOrderHistory() const {
        std::cout << "\n=== ORDER HISTORY ===" << std::endl;
        for (const auto& order : orderHistory) {
            std::cout << "Order ID: " << order.getOrderId() 
                      << " | User: " << order.getUserId()
                      << " | Amount: $" << std::fixed << std::setprecision(2) 
                      << order.getTotalAmount() << std::endl;
        }
    }
};

// Main function with interactive menu
int main() {
    OnlineStore store;
    std::string currentUser;
    bool loggedIn = false;

    std::cout << "=== WELCOME TO ONLINE STORE SYSTEM ===" << std::endl;
    std::cout << "Built with C++ STL containers for optimal performance" << std::endl;

    while (true) {
        std::cout << "\n=== MAIN MENU ===" << std::endl;
        std::cout << "1. Register User" << std::endl;
        std::cout << "2. Login" << std::endl;
        std::cout << "3. View Products" << std::endl;
        std::cout << "4. Search Products" << std::endl;
        std::cout << "5. Add to Cart" << std::endl;
        std::cout << "6. View Cart" << std::endl;
        std::cout << "7. Checkout" << std::endl;
        std::cout << "8. View Order History" << std::endl;
        std::cout << "9. Performance Demo" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Choose option: ";

        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string username, email;
                std::cout << "Enter username: ";
                std::cin >> username;
                std::cout << "Enter email: ";
                std::cin >> email;
                store.registerUser(username, email);
                break;
            }

            case 2: {
                std::string username;
                std::cout << "Enter username: ";
                std::cin >> username;
                if (store.loginUser(username)) {
                    currentUser = username;
                    loggedIn = true;
                }
                break;
            }

            case 3: {
                store.displayAllProducts();
                store.displayCategories();
                break;
            }

            case 4: {
                std::cout << "Search by: 1) Category 2) Name: ";
                int searchChoice;
                std::cin >> searchChoice;
                
                if (searchChoice == 1) {
                    std::string category;
                    std::cout << "Enter category: ";
                    std::cin >> category;
                    auto results = store.searchByCategory(category);
                    
                    if (results.empty()) {
                        std::cout << "No products found in category: " << category << std::endl;
                    } else {
                        std::cout << "\nProducts in " << category << ":" << std::endl;
                        for (const auto& product : results) {
                            product.display();
                        }
                    }
                } else if (searchChoice == 2) {
                    std::string name;
                    std::cout << "Enter product name: ";
                    std::cin.ignore();
                    std::getline(std::cin, name);
                    auto results = store.searchByName(name);
                    
                    if (results.empty()) {
                        std::cout << "No products found matching: " << name << std::endl;
                    } else {
                        std::cout << "\nProducts matching '" << name << "':" << std::endl;
                        for (const auto& product : results) {
                            product.display();
                        }
                    }
                }
                break;
            }

            case 5: {
                if (!loggedIn) {
                    std::cout << "Please login first!" << std::endl;
                    break;
                }
                
                int productId, quantity;
                std::cout << "Enter product ID: ";
                std::cin >> productId;
                std::cout << "Enter quantity: ";
                std::cin >> quantity;

                Product* product = store.findProduct(productId);
                if (product) {
                    Cart* cart = store.getUserCart(currentUser);
                    if (cart) {
                        cart->addItem(*product, quantity);
                    }
                } else {
                    std::cout << "Product not found!" << std::endl;
                }
                break;
            }

            case 6: {
                if (!loggedIn) {
                    std::cout << "Please login first!" << std::endl;
                    break;
                }
                
                Cart* cart = store.getUserCart(currentUser);
                if (cart) {
                    cart->displayCart();
                }
                break;
            }

            case 7: {
                if (!loggedIn) {
                    std::cout << "Please login first!" << std::endl;
                    break;
                }
                
                store.processCheckout(currentUser);
                break;
            }

            case 8: {
                store.displayOrderHistory();
                break;
            }

            case 9: {
                store.demonstratePerformanceOptimization();
                break;
            }

            case 0: {
                std::cout << "Thank you for using Online Store System!" << std::endl;
                return 0;
            }

            default: {
                std::cout << "Invalid choice! Please try again." << std::endl;
                break;
            }
        }
    }

    return 0;
}