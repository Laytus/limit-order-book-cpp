#pragma once

#include "lob/types.hpp"

namespace lob {

    struct Order
    {
        OrderId order_id {};
        Timestamp ts {};
        Side side {};
        Price price {};
        Qty qty {};
    };
    
} // namespace lob