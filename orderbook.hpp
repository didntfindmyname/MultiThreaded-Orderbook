#pragma once

#include "order.hpp"
#include <map>
#include <vector>
#include <deque>


class OrderBook{
private:
    std::map<int, std::deque<Order>, std::greater<int>> bids;
    std::map<int, std::deque<Order>> asks;

public:
    std::vector<Trade> process(Order order);
    void print();


private:

    void matchBuy(Order &order, std::vector<Trade> &trades);
    void matchSell(Order &order, std::vector<Trade> &trades);

};




