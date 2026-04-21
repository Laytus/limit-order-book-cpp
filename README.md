> Work in progress — designed as a portfolio project for quant finance and systems programming roles.

# limit-order-book-cpp

A modern C++ limit order book and matching engine focused on price-time priority, clean architecture, and reproducible builds.

## Project Goal

This project simulates a single-instrument limit order book from CSV order events. It supports a portfolio-ready MVP aligned with quant finance and systems programming:

- limit order adds
- cancellations
- market buy / market sell orders
- price-time priority matching
- trade generation
- final book snapshot
- summary statistics

## MVP Scope

Supported actions:

- `ADD`
- `CANCEL`
- `MARKET_BUY`
- `MARKET_SELL`

Explicitly out of scope for v1:

- modify/replace order
- iceberg orders
- hidden liquidity
- multi-symbol support
- networking
- persistence
- concurrency

## Input Format

CSV schema:

```csv
ts,action,order_id,side,price,qty
```

Example:

```csv
ts,action,order_id,side,price,qty
1,ADD,101,BUY,100.50,20
2,ADD,102,SELL,100.70,10
3,ADD,103,SELL,100.50,15
4,MARKET_BUY,0,,0,12
5,CANCEL,102,,0,0
```

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/lob_engine
```

## Project Structure

```txt
limit-order-book-cpp/
├── CMakeLists.txt
├── README.md
├── app/
├── include/lob/
├── src/
├── tests/
├── sample_data/
└── docs/
```

## Planned Deliverables

- CSV event parser
- order book state
- matching engine
- trade log
- final book snapshot
- summary metrics
- focused correctness tests
