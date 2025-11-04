// ===== MAIN.CPP HEADER =====

// Include standard libraries
#include <iostream>
#include <string>
using namespace std;

// Include service headers
#include "services/AuthService.h"
#include "services/StockService.h"
#include "services/PortfolioService.h"
#include "services/TradeService.h"
#include "services/TransactionService.h"

// Include model headers (if needed for references)
#include "models/User.h"
#include "models/Stock.h"
#include "models/Holding.h"
#include "models/Transaction.h"

// Include exception headers
#include "exceptions/AuthErrors.h"
#include "exceptions/StockErrors.h"
#include "exceptions/TradeErrors.h"

// Include utilities
#include "utils/FileHandler.h"

int main() {
    AuthService auth;
    StockService stockService;
    PortfolioService portfolioService;
    TransactionService transactionService;
    TradeService tradeService(portfolioService);
    tradeService.setTransactionService(transactionService); // Link transaction logging

    int choice;

    do {
        cout << "\n===== STOCK MANAGEMENT APP =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int id;
            string name, email, password, role;
            cout << "Enter ID: "; cin >> id;
            cout << "Enter Name: "; cin >> name;
            cout << "Enter Email: "; cin >> email;
            cout << "Enter Password: "; cin >> password;
            cout << "Enter Role (USER/ADMIN): "; cin >> role;

            try {
                auth.registerUser(id, name, email, password, role);
            } catch (DuplicateEmailError &e) {
                cout << " Error: " << e.what() << endl;
            }

        } else if (choice == 2) {
            string email, password;
            cout << "Enter Email: "; cin >> email;
            cout << "Enter Password: "; cin >> password;

            try {
                User u = auth.loginUser(email, password);
                cout << "\n Welcome " << u.getName() << " (" << u.getRole() << ")\n";

                int dashboard;
                do {
                    if (u.getRole() == "ADMIN") {
                        cout << "\n--- ADMIN DASHBOARD ---\n";
                        cout << "1. Add Stock\n2. Update Stock\n3. Delete Stock\n4. List Stocks\n0. Logout\n";
                        cout << "Enter choice: "; cin >> dashboard;

                        if (dashboard == 1) {
                            int sid, qty;
                            double price;
                            string sname;
                            cout << "Stock ID: "; cin >> sid;
                            cout << "Stock Name: "; cin >> sname;
                            cout << "Price: "; cin >> price;
                            cout << "Quantity: "; cin >> qty;
                            try {
                                stockService.addStock(sid, sname, price, qty);
                            } catch (InvalidStockValueError &e) {
                                cout << " Error: " << e.what() << endl;
                            }

                        } else if (dashboard == 2) {
                            int sid, qty;
                            double price;
                            cout << "Stock ID: "; cin >> sid;
                            cout << "New Price (-1 to skip): "; cin >> price;
                            cout << "New Quantity (-1 to skip): "; cin >> qty;
                            try {
                                stockService.updateStock(sid, price, qty);
                            } catch (StockNotFoundError &e) {
                                cout << " Error: " << e.what() << endl;
                            }

                        } else if (dashboard == 3) {
                            int sid;
                            cout << "Stock ID to delete: "; cin >> sid;
                            try {
                                stockService.deleteStock(sid);
                            } catch (StockNotFoundError &e) {
                                cout << " Error: " << e.what() << endl;
                            }

                        } else if (dashboard == 4) {
                            stockService.listStocks();
                        }

                    } else { // USER DASHBOARD
                        cout << "\n--- USER DASHBOARD ---\n";
                        cout << "1. List Stocks\n2. Buy Stock\n3. Sell Stock\n4. Portfolio\n5. Transaction History\n0. Logout\n";
                        cout << "Enter choice: "; cin >> dashboard;

                        if (dashboard == 1) {
                            stockService.listStocks();

                        } else if (dashboard == 2) {
                            int sid, qty;
                            cout << "Stock ID to buy: "; cin >> sid;
                            cout << "Quantity: "; cin >> qty;

                            try {
                                Stock &s = stockService.getStockById(sid);
                                tradeService.buyStock(u, s, qty);
                            } catch (exception &e) {
                                cout << " Error: " << e.what() << endl;
                            }

                        } else if (dashboard == 3) {
                            int sid, qty;
                            cout << "Stock ID to sell: "; cin >> sid;
                            cout << "Quantity: "; cin >> qty;

                            try {
                                Stock &s = stockService.getStockById(sid);
                                tradeService.sellStock(u, s, qty);
                            } catch (exception &e) {
                                cout << " Error: " << e.what() << endl;
                            }

                        } else if (dashboard == 4) {
                            portfolioService.showPortfolio(u.user_id, stockService.getAllStocks());

                        } else if (dashboard == 5) {
                            transactionService.showTransactions(u.user_id);
                        }
                    }

                } while (dashboard != 0);

            } catch (InvalidLoginError &e) {
                cout << " Error: " << e.what() << endl;
            }
        }

    } while (choice != 0);

    cout << "👋 Goodbye!" << endl;
    return 0;
}
