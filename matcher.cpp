#include "matcher.hpp"
#include<iostream>

Matcher::Matcher(TSQueue<Order> &i, TSQueue<Trade> &o) : inQ(i), outQ(o) {}

bool avg = 0;
int period = 5;


void Matcher::run() {

    static int cnt = 0;
    static long long total = 0;

    while(true) {
        Order o = inQ.pop();
        auto trades = ob.process(o);

        auto start = std::chrono::high_resolution_clock::now();
        auto end = std::chrono::high_resolution_clock::now();

        auto latency = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        for(auto &t : trades)
            outQ.push(t);

        total += latency;
        cnt += 1;

        if(avg && (cnt % period == 0)){
            std::cout << "Average Latency : " << (total/cnt) << " ns\n";
        }
        else std::cout << "Latency " << latency << "ns\n";

        ob.print();
    }
}