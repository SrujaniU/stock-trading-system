#pragma once
#include "../models/Stock.h"
#include "../models/User.h"
#include "../exceptions/TradeErrors.h"
#include "PortfolioService.h"
#include "TransactionService.h"
#include <iostream>
using namespace std;

class TradeService {
private:
    PortfolioService &portfolioService;
    TransactionService *transactionService; // pointer to link external TransactionService

public:
    TradeService(PortfolioService &ps);

    void setTransactionService(TransactionService &ts);

    void buyStock(User &user, Stock &stock, int qty);
    void sellStock(User &user, Stock &stock, int qty);

    TransactionService* getTransactionService();
};
