#pragma once

#include "lob/types.hpp"

#include <optional>

namespace lob {

    struct Event {
        Timestamp ts {};
        Action action {};
        OrderId order_id {};

        std::optional<Side> side;
        std::optional<Price> price;
        std::optional<Qty> qty;
    };

} // namespace lob