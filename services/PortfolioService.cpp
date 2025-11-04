// #include "../models/Holding.cpp"
// #include "../models/Stock.cpp"
// #include "../exceptions/TradeErrors.cpp"
// #include <vector>
// #include <iostream>
// using namespace std;

// class PortfolioService {
// private:
//     vector<Holding> holdings;

// public:
//     PortfolioService() {}

//     // Add or update holding
//     void addOrUpdateHolding(int user_id, int stock_id, int qty, double price) {
//         for (auto &h : holdings) {
//             if (h.user_id == user_id && h.stock_id == stock_id) {
//                 // Update average buy price
//                 double total_cost = h.avg_buy_price * h.quantity + price * qty;
//                 h.quantity += qty;
//                 h.avg_buy_price = total_cost / h.quantity;
//                 return;
//             }
//         }
//         holdings.push_back(Holding(user_id, stock_id, qty, price));
//     }

//     // Reduce holding when selling
//     void reduceHolding(int user_id, int stock_id, int qty) {
//         for (auto &h : holdings) {
//             if (h.user_id == user_id && h.stock_id == stock_id) {
//                 if (h.quantity < qty)
//                     throw InsufficientStockError("Not enough stock to sell!");
//                 h.quantity -= qty;
//                 return;
//             }
//         }
//         throw NotOwnedStockError("You do not own this stock!");
//     }

//     // Get portfolio for a user
//     void showPortfolio(int user_id, vector<Stock> &stocks) {
//         cout << "\n--- Portfolio ---\n";
//         bool found = false;
//         for (auto &h : holdings) {
//             if (h.user_id == user_id && h.quantity > 0) {
//                 for (auto &s : stocks) {
//                     if (s.stock_id == h.stock_id) {
//                         double total_value = s.price * h.quantity;
//                         double profit_loss = (s.price - h.avg_buy_price) * h.quantity;
//                         cout << s.name
//                              << " | Qty: " << h.quantity
//                              << " | Current Price: " << s.price
//                              << " | Total Value: " << total_value
//                              << " | P/L: " << profit_loss << endl;
//                         found = true;
//                     }
//                 }
//             }
//         }
//         if (!found) cout << "No holdings found.\n";
//     }
// };

#include "PortfolioService.h"

PortfolioService::PortfolioService() {}

void PortfolioService::addHolding(int user_id, int stock_id, int qty, double price) {
    for (auto &h : holdings) {
        if (h.user_id == user_id && h.stock_id == stock_id) {
            double total_cost = h.avg_buy_price * h.quantity + price * qty;
            h.quantity += qty;
            h.avg_buy_price = total_cost / h.quantity;
            return;
        }
    }
    holdings.push_back(Holding(user_id, stock_id, qty, price));
}

void PortfolioService::removeHolding(int user_id, int stock_id, int qty) {
    for (auto &h : holdings) {
        if (h.user_id == user_id && h.stock_id == stock_id) {
            if (h.quantity < qty)
                throw InsufficientStockError("Not enough stock to sell!");
            h.quantity -= qty;
            return;
        }
    }
    throw NotOwnedStockError("You do not own this stock!");
}

int PortfolioService::getHoldingQuantity(int user_id, int stock_id) {
    for (auto &h : holdings) {
        if (h.user_id == user_id && h.stock_id == stock_id) {
            return h.quantity;
        }
    }
    return 0; // If not owned
}

void PortfolioService::showPortfolio(int user_id, vector<Stock> &stocks) {
    cout << "\n--- Portfolio ---\n";
    bool found = false;
    for (auto &h : holdings) {
        if (h.user_id == user_id && h.quantity > 0) {
            for (auto &s : stocks) {
                if (s.stock_id == h.stock_id) {
                    double total_value = s.price * h.quantity;
                    double profit_loss = (s.price - h.avg_buy_price) * h.quantity;
                    cout << s.name
                         << " | Qty: " << h.quantity
                         << " | Current Price: " << s.price
                         << " | Total Value: " << total_value
                         << " | P/L: " << profit_loss << endl;
                    found = true;
                }
            }
        }
    }
    if (!found) cout << "No holdings found.\n";
}
