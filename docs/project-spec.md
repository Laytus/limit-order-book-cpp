# Project Spec – `limit-order-book-cpp` (lob)

## Objective

A modern C++ CLI tool that reads order events from CSV, simulates a single-instrument limit order book with price-time priority, executes trades, and prints trades plus final book state and summary statistics.

## Functional Scope

### Supported Actions

- `ADD`
- `CANCEL`
- `MARKET_BUY`
- `MARKET_SELL`

### Matching Rule

- price-time priority
- best price first
- FIFO inside each price level

## Non-Goals for v1

Not included in MVP:

- modify/replace order
- iceberg orders
- stop orders
- hidden orders
- partial cancel
- multiple symbols
- persistence/database
- sockets/network feed
- GUI/web frontend
- latency benchmarking
- concurrency/multithreading

## Input Specification

CSV schema:

```csv
ts,action,order_id,side,price,qty
```

## Validation Rules

### `ADD`

- `order_id` > 0
- `side` must be `BUY` or `SELL`
- `price` > 0
- `qty` > 0

### `CANCEL`

- `order_by` > 0

### `MARKET_BUY`/`MARKET_SELL`

- `qty` > 0

Malformed input should stop execution with a non-zero exit code.

## Output Specification

The CLI should print:

#### 1. Trades

A structured trade log containing:

- aggressor timestamp
- aggressor side
- execution price
- execution quantity
- resting order id

#### 2. Final Book

Aggregated price levels for bids and asks.

#### 3. Summary

- events processed
- resting orders
- trades executed
- total traded quantity
- best bid
- best ask
- spread
- mid-price

## Core Domain Types

#### Side

- `Buy`
- `Sell`

#### Action

- `Add`
- `Cancel`
- `MarketBuy`
- `MarketSell`


#### Event

Parsed input instruction.

#### Order

Resting or incoming order.

#### Trade

Represents one execution.

## Module Responsabilities

#### `csv_reader`

Reads and validates CSV rows into events.

#### `order_book`

Stores bids/asks and resting orders.

#### `matching_engine`

Applies events and produces trades.

#### `stats`

Computes summary metrics.

#### `main` 

CLI entrypoint and orchestration only.

## Recommended Data Structures

#### Bids

`std::map<Price, std::deque<Order>, std::greater<Price>>`

#### Asks

`std::map<Price, std::deque<Order>, std::less<Price>>`

#### Cancel Lookup

`std::unordered_map<OrderId, ...>`

For MVP, a simple lazy-cancel strategy is acceptable if needed.

## MVP Acceptance Criteria

The MVP is complete when:

- the project builds cleanly with CMake
- CSV events parse correctly
- matching logic works
- partial fills work
- marker orders work
- cancel work
- trades are printed
- final book snapshot is printed
- summary stats are printed
- at least 3–5 focused tests pass