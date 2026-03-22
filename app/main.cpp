#include "lob/csv_reader.hpp"
#include "lob/event.hpp"
#include "lob/types.hpp"

#include <exception>
#include <iostream>
#include <optional>
#include <string>

namespace {

const char* to_string(lob::Action action) {
    switch (action) {
        case lob::Action::Add:
            return "ADD";
        case lob::Action::Cancel:
            return "CANCEL";
        case lob::Action::MarketBuy:
            return "MARKET_BUY";
        case lob::Action::MarketSell:
            return "MARKET_SELL";
    }

    return "UNKNOWN";
}

const char* to_string(lob::Side side) {
    switch (side) {
        case lob::Side::Buy:
            return "BUY";
        case lob::Side::Sell:
            return "SELL";
    }

    return "UNKNOWN";
}

void print_optional_side(const std::optional<lob::Side>& side) {
    if (side.has_value()) {
        std::cout << to_string(*side);
    } else {
        std::cout << "n/a";
    }
}

void print_optional_price(const std::optional<lob::Price>& price) {
    if (price.has_value()) {
        std::cout << *price;
    } else {
        std::cout << "n/a";
    }
}

void print_optional_qty(const std::optional<lob::Qty>& qty) {
    if (qty.has_value()) {
        std::cout << *qty;
    } else {
        std::cout << "n/a";
    }
}

void print_event(const lob::Event& ev) {
    std::cout << "ts=" << ev.ts
              << " action=" << to_string(ev.action)
              << " order_id=" << ev.order_id
              << " side=";
    print_optional_side(ev.side);

    std::cout << " price=";
    print_optional_price(ev.price);

    std::cout << " qty=";
    print_optional_qty(ev.qty);

    std::cout << "\n";
}

} // anonymous namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Ussage: lob_engine <csv-file>\n";
        return 1;
    }

    try {
        const std::string path = argv[1];

        lob::CsvReader reader;
        const auto events = reader.read_events(path);

        std::cout << "Loaded " << events.size() << " events from " << path << "\n\n";

        for (const auto& ev : events) {
            print_event(ev);
        }

        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
}