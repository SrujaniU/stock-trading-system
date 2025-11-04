#pragma once
#include "../models/Transaction.h"
#include <vector>
#include<ctime>
#include <iostream>
using namespace std;

class TransactionService {
private:
    vector<Transaction> transactions;
    int next_id=1;
    string filename = "data/transactions.txt";


public:
    TransactionService();

    void recordTransaction(int user_id, int stock_id, int qty, double price, string type);
    void showTransactions(int user_id);
};
