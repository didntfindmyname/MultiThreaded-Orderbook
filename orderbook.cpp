#include "orderbook.hpp"
#include<iostream>

std::vector<Trade> OrderBook::process(Order order) {
    std::vector<Trade> Trades;

    if(order.side == Side::BUY){
        matchBuy(order, Trades);
    }
    else{
        matchSell(order, Trades);
    }

    return Trades;
}

void OrderBook::matchBuy(Order &order, std::vector<Trade> &trades){
    while(order.quantity > 0 && !asks.empty()){

        auto match = asks.begin();

        if(match->first > order.price){
            // trade is not possible, he is asking for more than my price 
            break;
        }

        auto &deque = match->second;

        while(deque.size() && order.quantity > 0){
            Order &sell = deque.front();

            int quantity = std::min(order.quantity, sell.quantity);

            sell.quantity -= quantity;
            order.quantity -= quantity;

            if(sell.quantity == 0){
                deque.pop_front();
            }
        }

        if(order.quantity > 0){
            // order will remain in the orderbook
        }

        if(deque.empty()){
            asks.erase(match);
        }
    }

    if(order.quantity > 0){
        bids[order.price].push_back(order);
    }
}

void OrderBook::matchSell(Order &order, std::vector<Trade> &trades){
    // i have to sell this at the highest price
    
    while(order.quantity > 0 && !bids.empty()){

        auto match = bids.begin();

        if(match->first < order.price){
            break;
        }

        auto &deque = match->second;

        while(order.quantity > 0 && deque.size()){

            Order &buy = deque.front();

            int quantity = std::min(buy.quantity, order.quantity);

            order.quantity -= quantity;
            buy.quantity -= quantity;

            if(buy.quantity == 0){
                deque.pop_front();
            }

            
        }

        if(deque.empty()){
            bids.erase(match);
        }
    
    }
    
    if(order.quantity > 0){
        asks[order.price].push_back(order);
    }
}

void OrderBook::print() {
    std::cout << "\n----- ORDER BOOK -----\n";

    std::cout << "SELL:\n";
    for(auto &p : asks) {
        int price = p.first;
        int total = 0;
        for(auto &o : p.second) total += o.quantity;
        std::cout << price << " | " << total << "\n";
    }

    std::cout << "BUY:\n";
    for(auto &p : bids) {
        int price = p.first;
        int total = 0;
        for(auto &o : p.second) total += o.quantity;
        std::cout << price << " | " << total << "\n";
    }

    std::cout << "----------------------\n";
}