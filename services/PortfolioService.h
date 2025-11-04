#pragma once
#include "../models/Holding.h"
#include "../exceptions/TradeErrors.h"
#include "../models/Stock.h"
#include <vector>
#include <iostream>
using namespace std;

class PortfolioService {
private:
    vector<Holding> holdings;
    string filename = "data/portfolio.txt";


public:
    PortfolioService();
    

    // Add or update holding (used in buyStock)
    void addHolding(int user_id, int stock_id, int qty, double price);

    // Remove holding (used in sellStock)
    void removeHolding(int user_id, int stock_id, int qty);

    // Get quantity of a stock that a user owns
    int getHoldingQuantity(int user_id, int stock_id);

    // Show portfolio
    void showPortfolio(int user_id, vector<Stock> &stocks);
};
