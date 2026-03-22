#include "lob/order_book.hpp"

#include <stdexcept>

namespace lob {

void OrderBook::add_order(const Order& order) {
    if (order.qty <= 0) {
        throw std::runtime_error("cannot add order with qty <= 0");
    }
    
    if (order.price <= 0.0) {
        throw std::runtime_error("cannot add order with price <= 0");
    }

    if (order.side == Side::Buy) {
        bids_[order.price].push_back(order);
    } else {
        asks_[order.price].push_back(order);
    }
}

bool OrderBook::cancel_order(OrderId order_id) {
    return canceled_orders_.insert(order_id).second;
}

std::optional<Price> OrderBook::best_bid() const {
    if (bids_.empty()) {
        return std::nullopt;
    }

    return bids_.begin()->first;
}

std::optional<Price> OrderBook::best_ask() const {
    if (asks_.empty()) {
        return std::nullopt;
    }

    return asks_.begin()->first;
}

const OrderBook::BidLevels& OrderBook::bids() const {
    return bids_;
}

const OrderBook::AskLevels& OrderBook::asks() const {
    return asks_;
}

OrderBook::BidLevels& OrderBook::bid_levels() {
    return bids_;
}

OrderBook::AskLevels& OrderBook::ask_levels() {
    return asks_;
}

bool OrderBook::is_canceled(OrderId order_id) const {
    return canceled_orders_.find(order_id) != canceled_orders_.end();
}

} // namespace lob