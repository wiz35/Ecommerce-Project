#ifndef ECOMMERCE_HPP
#define ECOMMERCE_HPP

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>
#include <random>
#include <set>

using namespace std;

//classes main 
class User;
class Product;
class ShoppingCart;
class Order;
class Review;
class Coupon;
class Customer;
class Admin;
class CartItem;

// Function prototypes (to be called)
void clearScreen();
void loading(const string& msg = "Loading", int t = 3);
void printHeader(const string& t);
void printSubHeader(const string& t);
string getCurrentDateTime();
void pauseSystem();

// Class declarations
class Review {
private:
    int rid, pid, custId, stars;
    string custName, comm, dt;
public:
    Review(int rid, int pid, int custId, string custName, int stars, string comm);
    int getId() const;
    int getProductId() const;
    int getCustomerId() const;
    string getCustomerName() const;
    int getRating() const;
    string getComment() const;
    string getDate() const;
    void display() const;
    string serialize() const;
    static Review deserialize(const string& data);
};

class Coupon {
private:
    string code, expDate;
    double disc, minAmt;
    bool active;
public:
    Coupon(string code, double disc, double minAmt, string expDate);
    string getCode() const;
    double getDiscountPercent() const;
    double getMinOrderAmount() const;
    bool getIsActive() const;
    string getExpiryDate() const;
    void deactivate();
    double calculateDiscount(double orderAmt) const;
    void display() const;
};

class Product {
private:
    int pid, stock, revCnt;
    string pname, desc, cat;
    vector<string> tags;
    double price, avgRate;
public:
    Product(int pid, string pname, string desc, double price, int stock, string cat);
    int getId() const;
    string getName() const;
    string getDescription() const;
    double getPrice() const;
    int getStockQuantity() const;
    string getCategory() const;
    vector<string> getTags() const;
    double getAvgRating() const;
    int getReviewCount() const;
    void setPrice(double newPrice);
    void setDescription(string newDesc);
    void setStockQuantity(int q);
    void addTag(const string& tag);
    bool isInStock() const;
    void decreaseStock(int q);
    void updateRating(double newRate);
    void display() const;
    string serialize() const;
};

class User {
protected:
    int id;
    string username, email, password, regDate;
    bool isActive;
public:
    User(int id, string username, string email, string password);
    virtual ~User();
    int getId() const;
    string getUsername() const;
    string getEmail() const;
    string getRegistrationDate() const;
    bool getIsActive() const;
    bool authenticate(const string& inputPassword) const;
    void deactivate();
    void activate();
    virtual void displayInfo() const;
    virtual string serialize() const;
};

class CartItem {
private:
    shared_ptr<Product> prod;
    int qty;
    string addedDate;
public:
    CartItem(shared_ptr<Product> prod, int qty);
    shared_ptr<Product> getProduct() const;
    int getQuantity() const;
    double getSubtotal() const;
    string getDateAdded() const;
    void setQuantity(int newQty);
    void display() const;
};

class ShoppingCart {
private:
    vector<CartItem> items;
    string lastMod;
public:
    ShoppingCart();
    void addItem(shared_ptr<Product> prod, int qty);
    bool removeItem(int pid);
    void updateQuantity(int pid, int newQty);
    void clear();
    double getTotalAmount() const;
    int getTotalItems() const;
    bool isEmpty() const;
    const vector<CartItem>& getItems() const;
    void display() const;
};

class Customer : public User {
private:
    string shipAddr, payInfo;
    unique_ptr<ShoppingCart> cart;
    vector<shared_ptr<Order>> orderHistory;
    vector<int> wishlist;
    double totalSpent;
public:
    Customer(int id, string username, string email, string password, string shipAddr, string payInfo);
    string getShippingAddress() const;
    string getPaymentInfo() const;
    ShoppingCart* getCart() const;
    vector<int> getWishlist() const;
    double getTotalSpent() const;
    void setShippingAddress(const string& address);
    void setPaymentInfo(const string& payment);
    void addToWishlist(int productId);
    bool removeFromWishlist(int productId);
    bool isInWishlist(int productId) const;
    void displayWishlist() const;
    void addOrder(shared_ptr<Order> order);
    void viewOrderHistory() const;
    void addSpending(double amount);
    void displayInfo() const override;
    string serialize() const override;
};

class Admin : public User {
private:
    string role, dept;
public:
    Admin(int id, string username, string email, string password, string role, string dept);
    string getRole() const;
    string getDepartment() const;
    void addProduct(vector<shared_ptr<Product>>& inv, shared_ptr<Product> prod);
    void removeProduct(vector<shared_ptr<Product>>& inv, int pid);
    void displayInfo() const override;
    string serialize() const override;
};

class Order {
private:
    int id, customerId;
    vector<CartItem> items;
    double totalAmount, discountAmount;
    string orderDate, status, shipAddr, paymentMethod, deliveryDate, trackingNumber;
public:
    Order(int id, int customerId, const vector<CartItem>& items, double totalAmount, double discountAmount, string shipAddr, string paymentMethod);
    int getId() const;
    int getCustomerId() const;
    const vector<CartItem>& getItems() const;
    double getTotalAmount() const;
    double getDiscountAmount() const;
    string getStatus() const;
    string getOrderDate() const;
    string getDeliveryDate() const;
    string getTrackingNumber() const;
    string getShippingAddress() const;
    string getPaymentMethod() const;
    void setStatus(const string& newStatus);
    void setDeliveryDate(const string& date);
    void generateTrackingNumber();
    void calculateDeliveryDate();
    double getFinalAmount() const;
    int getTotalItems() const;
    void display() const;
    void displaySummary() const;
    string serialize() const;
};

class ECommerceSystem {
private:
    vector<shared_ptr<Product>> inventory;
    vector<shared_ptr<Customer>> customers;
    vector<shared_ptr<Admin>> admins;
    vector<shared_ptr<Order>> orders;
    vector<shared_ptr<Review>> reviews;
    vector<shared_ptr<Coupon>> coupons;
    shared_ptr<User> currUser;
    int nextPid, nextUid, nextOid, nextRid, nextNid;
public:
    ECommerceSystem();
    ~ECommerceSystem();
    void initSys();
    void addSampleProducts();
    void addSampleUsers();
    void addSampleCoupons();
    void run();
    void adminDashboard(shared_ptr<Admin> adm);
};

#endif