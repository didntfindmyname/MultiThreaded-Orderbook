#include <chrono>
#include <iostream>

int main() {
    auto start = std::chrono::high_resolution_clock::now();

    // simulate pushing N orders

    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "Latency: "
              << std::chrono::duration_cast<std::chrono::microseconds>(end-start).count()
              << " us\n";
}