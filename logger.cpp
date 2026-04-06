#include "logger.hpp"

Logger::Logger(TSQueue<Trade> &q) : q(q) {}

void Logger::run() {
    while(true) {
        Trade t = q.pop();

        std::cout << "TRADE "
                  << t.buy_id << " "
                  << t.sell_id << " "
                  << t.price << " "
                  << t.quantity << "\n";
    }
}