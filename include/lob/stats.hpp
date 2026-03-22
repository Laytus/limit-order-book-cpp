#pragma once

#include "lob/order_book.hpp"
#include "lob/trade.hpp"
#include "lob/types.hpp"

#include <optional>
#include <vector>

namespace lob {

    struct SummaryStats {
        std::size_t events_processed {};
        std::size_t trades_executed {};
        Qty total_traded_qty {};

        std::optional<Price> best_bid;
        std::optional<Price> best_ask;
        std::optional<Price> spread;
        std::optional<Price> mid_price;
    };

    class Stats {
    public:
        SummaryStats compute(const OrderBook& book,
                             const std::vector<Trade>& trades,
                             std::size_t events_processed) const;
    };

} // namespace lob