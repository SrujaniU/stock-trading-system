// #include <string>
// using namespace std;

// class Holding {
// public:
//     int user_id;
//     int stock_id;
//     int quantity;
//     double avg_buy_price;

//     Holding(int uid, int sid, int qty, double price)
//         : user_id(uid), stock_id(sid), quantity(qty), avg_buy_price(price) {}
// };

#include "Holding.h"

Holding::Holding(int uid, int sid, int qty, double price) {
    user_id = uid; stock_id = sid; quantity = qty; avg_buy_price = price;
}
