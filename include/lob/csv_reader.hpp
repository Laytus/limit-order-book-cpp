#pragma once

#include "lob/event.hpp"

#include <string>
#include <vector>

namespace lob {

    class CsvReader {
    public:
        std::vector<Event> read_events(const std::string& path) const;
    };

} // namespace lob