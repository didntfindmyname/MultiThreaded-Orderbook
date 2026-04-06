#pragma once
#include "queue.hpp"
#include "order.hpp"
#include <iostream>

class Logger {
private:
    TSQueue<Trade> &q;

public:
    Logger(TSQueue<Trade> &q);
    void run();
};