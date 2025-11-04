// #include "../exceptions/TradeErrors.h"
// #include "../models/Stock.cpp"
// #include "PortfolioService.cpp"
// #include "../models/User.cpp"  
// #include "TransactionService.cpp"
// #include <iostream>
// using namespace std;

// class TradeService {
// private:
//     PortfolioService &portfolioService;
//     TransactionService *transactionService; // pointer to link external TransactionService

// public:
//     TradeService(PortfolioService &ps) : portfolioService(ps) {
//         transactionService = nullptr;
//     }

//     // Link TransactionService (set after creation)
//     void setTransactionService(TransactionService &ts) {
//         transactionService = &ts;
//     }

//     // Buy stocks
//     void buyStock(User &user, Stock &stock, int qty) {
//         if (stock.quantity < qty)
//             throw InsufficientStockError("Not enough stock to buy!");

//         double totalCost = qty * stock.price;
//         if (user.balance < totalCost)
//             throw InsufficientBalanceError("Not enough balance!");

//         // Update user balance and stock quantity
//         user.balance -= totalCost;
//         stock.quantity -= qty;

//         // Update portfolio
//         portfolioService.addHolding(user.user_id, stock.stock_id, qty, stock.price);

//         // Log transaction
//         if (transactionService != nullptr)
//             transactionService->recordTransaction(user.user_id, stock.stock_id, qty, stock.price, "BUY");

//         cout << "✅ Bought " << qty << " of " << stock.name << endl;
//     }

//     // Sell stocks
//     void sellStock(User &user, Stock &stock, int qty) {
//         int ownedQty = portfolioService.getHoldingQuantity(user.user_id, stock.stock_id);
//         if (ownedQty < qty)
//             throw NotOwnedStockError("You do not own enough stock to sell!");

//         double totalGain = qty * stock.price;
//         user.balance += totalGain;
//         stock.quantity += qty;

//         // Update portfolio
//         portfolioService.removeHolding(user.user_id, stock.stock_id, qty);

//         // Log transaction
//         if (transactionService != nullptr)
//             transactionService->recordTransaction(user.user_id, stock.stock_id, qty, stock.price, "SELL");

//         cout << "✅ Sold " << qty << " of " << stock.name << endl;
//     }

//     // Access TransactionService to show transactions
//     TransactionService* getTransactionService() {
//         return transactionService;
//     }
// };

#include "TradeService.h"

TradeService::TradeService(PortfolioService &ps) : portfolioService(ps) {
    transactionService = nullptr;
}

void TradeService::setTransactionService(TransactionService &ts) {
    transactionService = &ts;
}

void TradeService::buyStock(User &user, Stock &stock, int qty) {
    if (stock.quantity < qty)
        throw InsufficientStockError("Not enough stock to buy!");

    double totalCost = qty * stock.price;
    if (user.balance < totalCost)
        throw InsufficientBalanceError("Not enough balance!");

    // Update user balance and stock quantity
    user.balance -= totalCost;
    stock.quantity -= qty;

    // Update portfolio
    portfolioService.addHolding(user.user_id, stock.stock_id, qty, stock.price);

    // Log transaction
    if (transactionService != nullptr)
        transactionService->recordTransaction(user.user_id, stock.stock_id, qty, stock.price, "BUY");

    cout << "✅ Bought " << qty << " of " << stock.name << endl;
}

void TradeService::sellStock(User &user, Stock &stock, int qty) {
    int ownedQty = portfolioService.getHoldingQuantity(user.user_id, stock.stock_id);
    if (ownedQty < qty)
        throw NotOwnedStockError("You do not own enough stock to sell!");

    double totalGain = qty * stock.price;
    user.balance += totalGain;
    stock.quantity += qty;

    // Update portfolio
    portfolioService.removeHolding(user.user_id, stock.stock_id, qty);

    // Log transaction
    if (transactionService != nullptr)
        transactionService->recordTransaction(user.user_id, stock.stock_id, qty, stock.price, "SELL");

    cout << "✅ Sold " << qty << " of " << stock.name << endl;
}

TransactionService* TradeService::getTransactionService() {
    return transactionService;
}
