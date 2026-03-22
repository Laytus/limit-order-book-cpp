#include "lob/csv_reader.hpp"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace lob {
namespace {

// Remove leading and trailing spaces/tabs.
// We keep this local to the .cpp because it is only an implementation detail.
std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() &&
           (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) {
        ++start;
    }

    std::size_t end = s.size();
    while (end > start &&
           (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r')) {
        --end;
    }

    return s.substr(start, end - start);
}

// Simple CSV split for MVP.
// Assumption: no quoted fields, no escaped commas.
std::vector<std::string> split_csv_line(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;

    while (std::getline(ss, field, ',')) {
        fields.push_back(trim(field));
    }

    // Important edge case:
    // If line ends with a comma, std::getline won't add the final empty field.
    // Example: "a,b," should become ["a","b",""].
    if (!line.empty() && line.back() == ',') {
        fields.push_back("");
    }

    return fields;
}

Action parse_action(const std::string& s) {
    if (s == "ADD") {
        return Action::Add;
    }
    if (s == "CANCEL") {
        return Action::Cancel;
    }
    if (s == "MARKET_BUY") {
        return Action::MarketBuy;
    }
    if (s == "MARKET_SELL") {
        return Action::MarketSell;
    }

    throw std::runtime_error("invalid action: " + s);
}

Side parse_side(const std::string& s) {
    if (s == "BUY") {
        return Side::Buy;
    }
    if (s == "SELL") {
        return Side::Sell;
    }

    throw std::runtime_error("invalid side: " + s);
}

// Strict integer parse: entire string must be a valid integer.
std::int64_t parse_int64_strict(const std::string& s, const std::string& field_name) {
    if (s.empty()) {
        throw std::runtime_error("missing integer field: " + field_name);
    }

    std::size_t pos = 0;
    long long value = 0;

    try {
        value = std::stoll(s, &pos);
    } catch (const std::exception&) {
        throw std::runtime_error("invalid integer in field: " + field_name + " -> " + s);
    }

    if (pos != s.size()) {
        throw std::runtime_error("invalid integer in field: " + field_name + " -> " + s);
    }

    return static_cast<std::int64_t>(value);
}

// Strict floating-point parse: entire string must be a valid number.
double parse_double_strict(const std::string& s, const std::string& field_name) {
    if (s.empty()) {
        throw std::runtime_error("missing numeric field: " + field_name);
    }

    std::size_t pos = 0;
    double value = 0.0;

    try {
        value = std::stod(s, &pos);
    } catch (const std::exception&) {
        throw std::runtime_error("invalid numeric field: " + field_name + " -> " + s);
    }

    if (pos != s.size()) {
        throw std::runtime_error("invalid numeric field: " + field_name + " -> " + s);
    }

    return value;
}

void validate_header(const std::vector<std::string>& header) {
    const std::vector<std::string> expected = {
        "ts", "action", "order_id", "side", "price", "qty"
    };

    if (header.size() != expected.size()) {
        throw std::runtime_error("invalid CSV header: expected 6 columns");
    }

    for (std::size_t i = 0; i < expected.size(); ++i) {
        if (header[i] != expected[i]) {
            throw std::runtime_error("invalid CSV header: expected column '" +
                                     expected[i] + "' at position " + std::to_string(i));
        }
    }
}

Event parse_event_row(const std::vector<std::string>& fields, std::size_t row_number) {
    if (fields.size() != 6) {
        throw std::runtime_error("row " + std::to_string(row_number) +
                                 ": expected 6 columns, got " +
                                 std::to_string(fields.size()));
    }

    Event ev;
    ev.ts = parse_int64_strict(fields[0], "ts");
    ev.action = parse_action(fields[1]);
    ev.order_id = parse_int64_strict(fields[2], "order_id");

    // We parse conditionally depending on action.
    switch (ev.action) {
        case Action::Add:
            ev.side = parse_side(fields[3]);
            ev.price = parse_double_strict(fields[4], "price");
            ev.qty = parse_int64_strict(fields[5], "qty");

            if (ev.order_id <= 0) {
                throw std::runtime_error("row " + std::to_string(row_number) +
                                         ": ADD requires order_id > 0");
            }
            if (*ev.price <= 0.0) {
                throw std::runtime_error("row " + std::to_string(row_number) +
                                         ": ADD requires price > 0");
            }
            if (*ev.qty <= 0) {
                throw std::runtime_error("row " + std::to_string(row_number) +
                                         ": ADD requires qty > 0");
            }
            break;

        case Action::Cancel:
            if (ev.order_id <= 0) {
                throw std::runtime_error("row " + std::to_string(row_number) +
                                         ": CANCEL requires order_id > 0");
            }
            break;

        case Action::MarketBuy:
        case Action::MarketSell:
            ev.qty = parse_int64_strict(fields[5], "qty");

            if (*ev.qty <= 0) {
                throw std::runtime_error("row " + std::to_string(row_number) +
                                         ": market order requires qty > 0");
            }
            break;
    }

    return ev;
}

} // anonymous namespace

std::vector<Event> CsvReader::read_events(const std::string& path) const {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("failed to open file: " + path);
    }

    std::string line;
    std::vector<Event> events;

    // Read header
    if (!std::getline(input, line)) {
        throw std::runtime_error("empty CSV file: " + path);
    }

    validate_header(split_csv_line(line));

    // Read data rows
    std::size_t row_number = 1; // header is row 1
    while (std::getline(input, line)) {
        ++row_number;

        // Skip blank lines
        if (trim(line).empty()) {
            continue;
        }

        auto fields = split_csv_line(line);
        events.push_back(parse_event_row(fields, row_number));
    }

    return events;
}

} // namespace lob