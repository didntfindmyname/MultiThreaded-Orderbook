#pragma once
#include "queue.hpp"
#include "orderbook.hpp"

class Matcher {
private:
    TSQueue<Order> &inQ;
    TSQueue<Trade> &outQ;
    OrderBook ob;

public:
    Matcher(TSQueue<Order> &i, TSQueue<Trade> &o);
    void run();
};