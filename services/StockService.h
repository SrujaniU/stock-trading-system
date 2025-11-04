// #pragma once
// #include "../models/Stock.h"
// #include "../utils/FileHandler.h"
// #include <vector>
// #include <iostream>
// using namespace std;

// class StockService {
// private:
//     vector<Stock> stocks;
//     string filename = "data/stocks.txt";

//     void loadStocks() {
//         stocks.clear();
//         vector<string> lines = FileHandler::readFromFile(filename);
//         for (string line : lines)
//             stocks.push_back(Stock::deserialize(line));
//     }

//     void saveStocks() {
//         vector<string> lines;
//         for (auto &s : stocks) lines.push_back(s.serialize());
//         FileHandler::saveToFile(filename, lines);
//     }

// public:
//     StockService() { loadStocks(); }

//     void addStock(int id, string name, double price, int qty) {
//         for (auto &s : stocks) {
//             if (s.stock_id == id) { cout << "Stock ID exists!\n"; return; }
//         }
//         stocks.push_back(Stock(id, name, price, qty));
//         saveStocks();
//         cout << "✅ Stock added: " << name << endl;
//     }

//     Stock& getStockById(int id) {
//         loadStocks();
//         for (auto &s : stocks) if (s.stock_id == id) return s;
//         throw runtime_error("Stock not found!");
//     }

//     vector<Stock>& getAllStocks() {
//         loadStocks();
//         return stocks;
//     }

//     void updateStock(Stock &s) { saveStocks(); }
// };


#pragma once
#include "../models/Stock.h"
#include "../utils/FileHandler.h"
#include <vector>
#include <iostream>
using namespace std;

class StockService {
private:
    vector<Stock> stocks;
    string filename = "data/stocks.txt";

    void loadStocks();
    void saveStocks();

public:
    StockService();

    void addStock(int id, string name, double price, int qty);
    void updateStock(int id, double price=-1, int qty=-1);
    void deleteStock(int id);
    void listStocks();   


    Stock& getStockById(int id);
    vector<Stock>& getAllStocks();
};
