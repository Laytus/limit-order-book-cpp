#pragma once

#include "lob/types.hpp"

namespace lob {

    struct Trade {
        Timestamp ts {};
        Side aggressor_side {};
        OrderId resting_order_id {};
        Price price {};
        Qty qty {};
    };
} // namespace lob