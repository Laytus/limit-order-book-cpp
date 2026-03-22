#pragma once

#include "lob/event.hpp"
#include "lob/order_book.hpp"
#include "lob/trade.hpp"

#include <vector>

namespace lob {

class MatchingEngine {
public:
    void process_event(const Event& event);

    const OrderBook& book() const;
    const std::vector<Trade>& trades() const;

private:
    OrderBook book_;
    std::vector<Trade> trades_;

    void process_add(const Event& event);
    void process_market_buy(const Event& event);
    void process_market_sell(const Event& event);

    void match_buy_order(Order incoming);
    void match_sell_order(Order incoming);

    void execute_market_buy(Qty qty, Timestamp ts);
    void execute_market_sell(Qty qty, Timestamp ts);
};

} // namespace lob