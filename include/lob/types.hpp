#pragma once

#include <cstdint>

namespace lob {

    using OrderId = std::int64_t;
    using Timestamp = std::int64_t;
    using Qty = std::int64_t;
    using Price = double;

    enum class Side {
        Buy,
        Sell
    };

    enum class Action {
        Add,
        Cancel,
        MarketBuy,
        MarketSell
    };

} // namespace lob