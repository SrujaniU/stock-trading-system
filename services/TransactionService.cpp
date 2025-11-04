// #include "../models/Transaction.cpp"
// #include <vector>
// #include <iostream>
// using namespace std;

// class TransactionService {
// private:
//     vector<Transaction> transactions;
//     int next_id = 1;

// public:
//     TransactionService() {}

//     void recordTransaction(int user_id, int stock_id, int qty, double price, string type) {
//         Transaction t(next_id++, user_id, stock_id, qty, price, type);
//         transactions.push_back(t);
//         cout << "✅ Transaction recorded: " << type << " StockID " << stock_id << " Qty " << qty << endl;
//     }

//     void showTransactions(int user_id) {
//         cout << "\n--- Transaction History ---\n";
//         bool found = false;
//         for (auto &t : transactions) {
//             if (t.user_id == user_id) {
//                 t.display();
//                 found = true;
//             }
//         }
//         if (!found) cout << "No transactions found.\n";
//     }
// };

#include "TransactionService.h"
#include <fstream>
#include <sstream>
#include <ctime>

TransactionService::TransactionService() {
    next_id = 1;
    // Load transactions from file if available
    ifstream fin(filename);
    if (fin.is_open()) {
        string line;
        while (getline(fin, line)) {
            stringstream ss(line);
            int tid, uid, sid, qty;
            double price;
            string type, datetime;

            ss >> tid >> uid >> sid >> qty >> price >> type;
            getline(ss, datetime); // datetime may have spaces
            if (!datetime.empty() && datetime[0] == ' ')
                datetime.erase(0, 1);

            transactions.push_back(Transaction(tid, uid, sid, qty, price, type, datetime));
            if (tid >= next_id) next_id = tid + 1;
        }
        fin.close();
    }
}

void TransactionService::recordTransaction(int user_id, int stock_id, int qty, double price, string type) {
    // Get current datetime string
    time_t now = time(0);
    char* dt = ctime(&now);
    string datetime = string(dt);
    datetime.pop_back(); // remove newline

    Transaction t(next_id++, user_id, stock_id, qty, price, type, datetime);
    transactions.push_back(t);

    // Append to file
    ofstream fout(filename, ios::app);
    if (fout.is_open()) {
        fout << t.trans_id << " "
             << t.user_id << " "
             << t.stock_id << " "
             << t.quantity << " "
             << t.price << " "
             << t.type << " "
             << t.datetime << "\n";
        fout.close();
    }

    cout << "✅ Transaction recorded: " << type
         << " | StockID " << stock_id
         << " | Qty " << qty << endl;
}

void TransactionService::showTransactions(int user_id) {
    cout << "\n--- Transaction History ---\n";
    bool found = false;
    for (auto &t : transactions) {
        if (t.user_id == user_id) {
            t.display();
            found = true;
        }
    }
    if (!found) cout << "No transactions found.\n";
}
