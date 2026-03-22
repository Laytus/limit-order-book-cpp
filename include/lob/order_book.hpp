#pragma once

#include "lob/order.hpp"
#include "lob/types.hpp"

#include <deque>
#include <map>
#include <optional>
#include <unordered_set>
#include <vector>

namespace lob {

class OrderBook {
public:
    using BidLevels = std::map<Price, std::deque<Order>, std::greater<Price>>;
    using AskLevels = std::map<Price, std::deque<Order>, std::less<Price>>;

    void add_order(const Order& order);
    bool cancel_order(OrderId order_id);

    std::optional<Price> best_bid() const;
    std::optional<Price> best_ask() const;
    
    // Read-only access
    const BidLevels& bids() const;
    const AskLevels& asks() const;

    // Mutable access (needed by matching engine)
    BidLevels& bid_levels();
    AskLevels& ask_levels();

    bool is_canceled(OrderId order_id) const;

private:
    BidLevels bids_;
    AskLevels asks_;
    std::unordered_set<OrderId> canceled_orders_;
};

} // namespace lob