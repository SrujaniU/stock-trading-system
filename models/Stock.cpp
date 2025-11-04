// #include <string>
// using namespace std;

// class Stock {
// public:
//     int stock_id;
//     string name;
//     double price;
//     int quantity;

//     // Constructor
//     Stock(int id, string n, double p, int q)
//         : stock_id(id), name(n), price(p), quantity(q) {}
// };

#include "Stock.h"
#include <sstream>
#include <iostream>

// Default constructor
Stock::Stock() {
    stock_id = 0;
    name = "";
    price = 0;
    quantity = 0;
}

// Parameterized constructor
Stock::Stock(int id, string n, double p, int q) {
    stock_id = id;
    name = n;
    price = p;
    quantity = q;
}

// Getters
int Stock::getId() { return stock_id; }
string Stock::getName() { return name; }
double Stock::getPrice() { return price; }
int Stock::getQuantity() { return quantity; }

// Setters
void Stock::setPrice(double p) { price = p; }
void Stock::setQuantity(int q) { quantity = q; }

// Serialize stock to text line
string Stock::serialize() {
    stringstream ss;
    ss << stock_id << "," << name << "," << price << "," << quantity;
    return ss.str();
}

// Deserialize line to Stock object
Stock Stock::deserialize(string line) {
    stringstream ss(line);
    string token;
    int id, qty;
    string n;
    double p;

    getline(ss, token, ','); id = stoi(token);
    getline(ss, n, ',');
    getline(ss, token, ','); p = stod(token);
    getline(ss, token, ','); qty = stoi(token);

    return Stock(id, n, p, qty);
}
