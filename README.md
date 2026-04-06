# Multithreaded Order Book (C++)

## Features
- Limit order matching engine
- Multithreaded pipeline (producer → matcher → logger)
- FIFO price-time priority
- Latency measurement (nanoseconds)

## Architecture
- Thread-safe queues
- Single-threaded matching engine (deterministic)
- Asynchronous logging

## Commands
BUY price qty  
SELL price qty  

## Example
BUY 100 5  
SELL 100 3  

## Performance
- Latency: ~X ns per order
- Throughput: X orders/sec

## Future Improvements
- Lock-free queue (ring buffer)
- Cancel/Modify orders
- Array-based order book