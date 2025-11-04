// #include "../models/Stock.cpp"
// #include "../exceptions/StockErrors.cpp"
// #include <vector>
// #include <iostream>
// using namespace std;

// class StockService {
// private:
//     vector<Stock> stocks;

// public:
//     StockService() {}

//     // Add a new stock
//     void addStock(int id, string name, double price, int qty) {
//         if (price < 0 || qty < 0) 
//             throw InvalidStockValueError("Price or quantity cannot be negative!");

//         // Check if stock ID already exists
//         for (auto &s : stocks) {
//             if (s.stock_id == id) {
//                 cout << "⚠️ Stock ID already exists!" << endl;
//                 return;
//             }
//         }

//         stocks.push_back(Stock(id, name, price, qty));
//         cout << "✅ Stock added: " << name << endl;
//     }

//     // Update stock
//     void updateStock(int id, double price = -1, int qty = -1) {
//         for (auto &s : stocks) {
//             if (s.stock_id == id) {
//                 if (price >= 0) s.price = price;
//                 if (qty >= 0) s.quantity = qty;
//                 cout << "✅ Stock updated: " << s.name << endl;
//                 return;
//             }
//         }
//         throw StockNotFoundError("Stock not found!");
//     }

//     // Delete stock
//     void deleteStock(int id) {
//         for (auto it = stocks.begin(); it != stocks.end(); ++it) {
//             if (it->stock_id == id) {
//                 cout << "✅ Stock deleted: " << it->name << endl;
//                 stocks.erase(it);
//                 return;
//             }
//         }
//         throw StockNotFoundError("Stock not found!");
//     }

//     // List all stocks
//     void listStocks() {
//         if (stocks.empty()) {
//             cout << "No stocks available.\n";
//             return;
//         }
//         cout << "\n--- Available Stocks ---\n";
//         for (auto &s : stocks) {
//             cout << s.stock_id << " | " << s.name
//                  << " | Price: " << s.price
//                  << " | Qty: " << s.quantity << endl;
//         }
//     }

//     // Get stock by ID (used for trading)
//     Stock& getStockById(int id) {
//         for (auto &s : stocks) {
//             if (s.stock_id == id) return s;
//         }
//         throw StockNotFoundError("Stock not found!");
//     }

//     // Get all stocks (used for portfolio display)
//     vector<Stock>& getAllStocks() {
//         return stocks;
//     }
// };


#include "StockService.h"

void StockService::loadStocks() {
    stocks.clear();
    vector<string> lines = FileHandler::readFromFile(filename);
    for (string line : lines) stocks.push_back(Stock::deserialize(line));
}

void StockService::saveStocks() {
    vector<string> lines;
    for (auto &s : stocks) lines.push_back(s.serialize());
    FileHandler::saveToFile(filename, lines);
}

StockService::StockService() { loadStocks(); }

void StockService::addStock(int id, string name, double price, int qty) {
    for (auto &s : stocks) if (s.stock_id == id) { cout << "⚠️ Stock ID exists!\n"; return; }
    stocks.push_back(Stock(id, name, price, qty));
    saveStocks();
    cout << "✅ Stock added: " << name << endl;
}

void StockService::updateStock(int id, double price, int qty) {
    loadStocks();
    for (auto &s : stocks) {
        if (s.stock_id == id) {
            if (price >= 0) s.price = price;
            if (qty >= 0) s.quantity = qty;
            saveStocks();
            cout << "✅ Stock updated: " << s.name << endl;
            return;
        }
    }
    throw runtime_error("Stock not found!");
}

void StockService::deleteStock(int id) {
    loadStocks();
    for (auto it = stocks.begin(); it != stocks.end(); ++it) {
        if (it->stock_id == id) {
            cout << "✅ Stock deleted: " << it->name << endl;
            stocks.erase(it);
            saveStocks();
            return;
        }
    }
    throw runtime_error("Stock not found!");
}

void StockService::listStocks() {
    loadStocks();
    if (stocks.empty()) {
        cout << "No stocks available.\n";
        return;
    }
    cout << "\n--- Available Stocks ---\n";
    for (auto &s : stocks) {
        cout << s.stock_id << " | " << s.name
             << " | Price: " << s.price
             << " | Qty: " << s.quantity << endl;
    }
}


Stock& StockService::getStockById(int id) {
    loadStocks();
    for (auto &s : stocks) if (s.stock_id == id) return s;
    throw runtime_error("Stock not found!");
}

vector<Stock>& StockService::getAllStocks() {
    loadStocks();
    return stocks;
}
