#pragma once

class Holding {
public:
    int user_id;
    int stock_id;
    int quantity;
    double avg_buy_price;

    Holding(int uid, int sid, int qty, double price);
};
