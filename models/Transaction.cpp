// #include <string>
// #include <ctime>
// #include <iostream>
// using namespace std;

// class Transaction {
// public:
//     int trans_id;
//     int user_id;
//     int stock_id;
//     int quantity;
//     double price;
//     string type; // "BUY" or "SELL"
//     string datetime;

//     Transaction(int tid, int uid, int sid, int qty, double pr, string t) {
//         trans_id = tid;
//         user_id = uid;
//         stock_id = sid;
//         quantity = qty;
//         price = pr;
//         type = t;

//         // Get current date-time as string
//         time_t now = time(0);
//         char* dt = ctime(&now);
//         datetime = string(dt);
//         datetime.pop_back(); // remove newline
//     }

//     void display() {
//         cout << "[" << datetime << "] " << type 
//              << " | StockID: " << stock_id 
//              << " | Qty: " << quantity 
//              << " | Price: " << price << endl;
//     }
// };


#include "Transaction.h"
#include <iostream>
#include <ctime>
using namespace std;

Transaction::Transaction(int tid, int uid, int sid, int qty, double p, string t, string dt) {
    trans_id = tid;
    user_id = uid;
    stock_id = sid;
    quantity = qty;
    price = p;
    type = t;

    // If datetime is empty, set current time
    if (dt.empty()) {
        time_t now = time(0);
        char* dt_c = ctime(&now);
        string dt_str(dt_c);
        dt_str.pop_back(); // remove newline
        datetime = dt_str;
    } else {
        datetime = dt;
    }
}

// Optional display
void Transaction::display() {
    cout << "[" << datetime << "] " << type 
         << " | StockID: " << stock_id 
         << " | Qty: " << quantity 
         << " | Price: " << price << endl;
}


