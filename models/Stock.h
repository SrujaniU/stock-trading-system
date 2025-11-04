// #pragma once
// #include <string>
// using namespace std;

// class Stock {
// public:
//     int stock_id;
//     string name;
//     double price;
//     int quantity;

//     Stock() {}
//     Stock(int id, string n, double p, int q)
//         : stock_id(id), name(n), price(p), quantity(q) {}

//     string serialize() {
//         return to_string(stock_id) + "|" + name + "|" + to_string(price) + "|" + to_string(quantity);
//     }

//     static Stock deserialize(string line) {
//         Stock s;
//         size_t pos = 0;
//         string token;
//         int field = 0;

//         while ((pos = line.find("|")) != string::npos) {
//             token = line.substr(0, pos);
//             if (field == 0) s.stock_id = stoi(token);
//             else if (field == 1) s.name = token;
//             else if (field == 2) s.price = stod(token);

//             line.erase(0, pos + 1);
//             field++;
//         }
//         s.quantity = stoi(line);
//         return s;
//     }
// };


#pragma once
#include <string>
using namespace std;

class Stock {
public:
    int stock_id;
    string name;
    double price;
    int quantity;

    Stock();
    Stock(int id, string n, double p, int q);

    // Getters
    int getId();
    string getName();
    double getPrice();
    int getQuantity();

    // Setters
    void setPrice(double p);
    void setQuantity(int q);

    // File storage
    string serialize();
    static Stock deserialize(string line);
};
