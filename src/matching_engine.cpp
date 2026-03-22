#include "lob/matching_engine.hpp"

#include <algorithm>
#include <stdexcept>

namespace lob {
namespace {

// Remove canceled or empty orders from the front of a price level.
void prune_front(std::deque<Order>& level, const OrderBook& book) {
    while (!level.empty()) {
        const Order& front = level.front();

        if (front.qty <= 0 || book.is_canceled(front.order_id)) {
            level.pop_front();
        } else {
            break;
        }
    }
}

// Clean up the best ask side until the best level is usable or book is empty.
void prune_best_ask(OrderBook& book) {
    auto& asks = book.ask_levels();

    while (!asks.empty()) {
        auto it = asks.begin();
        prune_front(it->second, book);

        if (it->second.empty()) {
            asks.erase(it);
        } else {
            break;
        }
    }
}

// Clean up the best bid side until the best level is usable or book is empty.
void prune_best_bid(OrderBook& book) {
    auto& bids = book.bid_levels();

    while (!bids.empty()) {
        auto it = bids.begin();
        prune_front(it->second, book);

        if (it->second.empty()) {
            bids.erase(it);
        } else {
            break;
        }
    }
}

} // anonymous namespace

void MatchingEngine::process_event(const Event& event) {
    switch (event.action) {
        case Action::Add:
            process_add(event);
            break;
        
        case Action::Cancel:
            book_.cancel_order(event.order_id);
            break;
        
        case Action::MarketBuy:
            process_market_buy(event);
            break;
        
        case Action::MarketSell:
            process_market_sell(event);
            break;
    }
}

const OrderBook& MatchingEngine::book() const {
    return book_;
}

const std::vector<Trade>& MatchingEngine::trades() const {
    return trades_;
}

void MatchingEngine::process_add(const Event& event) {
    if (!event.side.has_value() || !event.price.has_value() || !event.qty.has_value()) {
        throw std::runtime_error("ADD event missing required fields");
    }

    Order incoming {
        event.order_id,
        event.ts,
        *event.side,
        *event.price,
        *event.qty
    };

    if (incoming.side == Side::Buy) {
        match_buy_order(incoming);
    } else {
        match_sell_order(incoming);
    }
}

void MatchingEngine::process_market_buy(const Event& event) {
    if (!event.qty.has_value()) {
        throw std::runtime_error("MARKET_BUY missing qty");
    }
    
    execute_market_buy(*event.qty, event.ts);
}

void MatchingEngine::process_market_sell(const Event& event) {
    if (!event.qty.has_value()) {
        throw std::runtime_error("MARKET_SELL missing qty");
    }
    
    execute_market_sell(*event.qty, event.ts);
}
void MatchingEngine::match_buy_order(Order incoming) {
    while (incoming.qty > 0) {
        prune_best_ask(book_);

        auto best_ask = book_.best_ask();
        if (!best_ask.has_value()) {
            break;
        }

        if (*best_ask > incoming.price) {
            break;
        }

        auto& asks = book_.ask_levels();
        auto best_level_it = asks.begin();
        auto& resting = best_level_it->second.front();

        const Qty executed_qty = std::min(incoming.qty, resting.qty);

        trades_.push_back(Trade{
            incoming.ts,
            Side::Buy,
            resting.order_id,
            resting.price,
            executed_qty
        });

        incoming.qty -= executed_qty;
        resting.qty -= executed_qty;

        prune_best_ask(book_);
    }

    if (incoming.qty > 0) {
        book_.add_order(incoming);
    }
}

void MatchingEngine::match_sell_order(Order incoming) {
    while (incoming.qty > 0) {
        prune_best_bid(book_);

        auto best_bid = book_.best_bid();
        if (!best_bid.has_value()) {
            break;
        }

        if (*best_bid > incoming.price) {
            break;
        }

        auto& bids = book_.bid_levels();
        auto best_level_it = bids.begin();
        auto& resting = best_level_it->second.front();

        const Qty executed_qty = std::min(incoming.qty, resting.qty);

        trades_.push_back(Trade{
            incoming.ts,
            Side::Sell,
            resting.order_id,
            resting.price,
            executed_qty
        });

        incoming.qty -= executed_qty;
        resting.qty -= executed_qty;

        prune_best_bid(book_);
    }

    if (incoming.qty > 0) {
        book_.add_order(incoming);
    }
}

void MatchingEngine::execute_market_buy(Qty qty, Timestamp ts) {
    while (qty > 0) {
        prune_best_ask(book_);

        auto best_ask = book_.best_ask();
        if (!best_ask.has_value()) {
            break;
        }

        auto& asks = book_.ask_levels();
        auto best_level_it = asks.begin();
        auto& resting = best_level_it->second.front();

        const Qty executed_qty = std::min(qty, resting.qty);

        trades_.push_back(Trade{
            ts,
            Side::Buy,
            resting.order_id,
            resting.price,
            executed_qty
        });

        qty -= executed_qty;
        resting.qty -= executed_qty;

        prune_best_ask(book_);
    }
}

void MatchingEngine::execute_market_sell(Qty qty, Timestamp ts) {
    while (qty > 0) {
        prune_best_bid(book_);

        auto best_bid = book_.best_bid();
        if (!best_bid.has_value()) {
            break;
        }

        auto& bids = book_.bid_levels();
        auto best_level_it = bids.begin();
        auto& resting = best_level_it->second.front();

        const Qty executed_qty = std::min(qty, resting.qty);

        trades_.push_back(Trade{
            ts,
            Side::Sell,
            resting.order_id,
            resting.price,
            executed_qty
        });

        qty -= executed_qty;
        resting.qty -= executed_qty;

        prune_best_bid(book_);
    }
}

} // namespace lob