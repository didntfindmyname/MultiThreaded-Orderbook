#pragma once 
#include <cstdint>

enum class Side{
    BUY, SELL
};

struct Order{
    int id;
    Side side;
    int price;
    int quantity;
    int64_t timestamp;
};

struct Trade{
    int buy_id;
    int sell_id;

    int price;
    int quantity;
};




