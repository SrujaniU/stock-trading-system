#pragma once
#include <string>
using namespace std;

class Transaction {
public:
    int trans_id;
    int user_id;
    int stock_id;
    int quantity;
    double price;
    string type;  // "BUY" or "SELL"
    string datetime;

    // Constructor
    Transaction(int tid, int uid, int sid, int qty, double p, string t, string dt="");

    // Optional: display function
    void display();
};
