#include "queue.hpp"
#include "matcher.hpp"
#include "logger.hpp"
#include <thread>
#include <chrono>
#include <random>

using namespace std;

// Order generate(int id) {
//     static mt19937 rng(42);

//     // cout << "Generated order " << id << "\n";

//     return {
//         id,
//         (rng()%2 ? Side::BUY : Side::SELL),
//         100 + (int)rng()%10,
//         1 + (int)rng()%5,
//         chrono::high_resolution_clock::now().time_since_epoch().count()
//     };
// }

int main() {
    TSQueue<Order> orderQ;
    TSQueue<Trade> tradeQ;

    Matcher matcher(orderQ, tradeQ);
    Logger logger(tradeQ);

    thread t1(&Matcher::run, &matcher);
    thread t2(&Logger::run, &logger);

    // Producer loop
    int id = 1;

    cout << "Welcome to the ORDER BOOK\n";

    while(true) {
        string type;cin >> type;

        if(type == "exit"){
            break;
        }

        int price, quantity;

        cout << "Enter price : ";
        cin >> price;

        cout << "Enter Quantity : ";
        cin >> quantity;


        Order ord;

        ord.quantity = quantity, ord.price = price;
        ord.id = id++;
        ord.timestamp = chrono::high_resolution_clock::now().time_since_epoch().count();

        if(type == "buy"){
            ord.side = Side::BUY;
        }
        else if(type == "sell"){
            ord.side = Side::SELL;
        }
        else{
            cout << "INVALID OPERATION\n";
            continue;
        }

        orderQ.push(ord);

    }

    t1.join();
    t2.join();
}