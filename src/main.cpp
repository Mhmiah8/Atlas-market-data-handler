#include <charconv>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

#include "metrics.h"
#include "order_book.h"

namespace {

bool parse_trade(std::string_view line, long long& timestamp_ms, double& price,
                 double& quantity, bool& is_buy) {
    std::string_view fields[4];
    std::size_t field_count = 0;
    std::size_t start = 0;
    while (start <= line.size()) {
        const std::size_t separator = line.find(',', start);
        if (field_count == 4) {
            return false;
        }
        fields[field_count++] = line.substr(start, separator - start);
        if (separator == std::string::npos) {
            break;
        }
        start = separator + 1;
    }

    if (field_count != 4 || fields[0].empty() || fields[1].empty() ||
        fields[2].empty() || fields[3].empty()) {
        return false;
    }

    const auto timestamp_result = std::from_chars(
        fields[0].data(), fields[0].data() + fields[0].size(), timestamp_ms);
    if (timestamp_result.ec != std::errc{} || timestamp_result.ptr != fields[0].data() + fields[0].size()) {
        return false;
    }

    const auto price_result = std::from_chars(
        fields[1].data(), fields[1].data() + fields[1].size(), price);
    if (price_result.ec != std::errc{} || price_result.ptr != fields[1].data() + fields[1].size()) {
        return false;
    }

    const auto quantity_result = std::from_chars(
        fields[2].data(), fields[2].data() + fields[2].size(), quantity);
    if (quantity_result.ec != std::errc{} || quantity_result.ptr != fields[2].data() + fields[2].size()) {
        return false;
    }

    if (fields[3] == "1") {
        is_buy = true;
    } else if (fields[3] == "0") {
        is_buy = false;
    } else {
        return false;
    }

    return true;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: atlas <csv-file-path>\n";
        return 1;
    }

    const std::string file_path = argv[1];
    std::ifstream input(file_path);
    if (!input.is_open()) {
        std::cerr << "Failed to open file: " << file_path << '\n';
        return 1;
    }

    OrderBook order_book;
    Metrics metrics;
    metrics.start();

    std::string line;
    line.reserve(64);
    std::size_t row_number = 0;
    while (std::getline(input, line)) {
        ++row_number;
        // Accept Windows (CRLF) line endings on every platform.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (row_number == 1 && line == "timestamp_ms,price,quantity,is_buy") {
            continue;
        }

        long long timestamp_ms = 0;
        double price = 0.0;
        double quantity = 0.0;
        bool is_buy = false;
        if (!parse_trade(line, timestamp_ms, price, quantity, is_buy)) {
            std::cerr << "Skipping malformed row " << row_number << '\n';
            continue;
        }

        order_book.add_trade(price, quantity, is_buy);
        if (order_book.get_trade_count() % 100000 == 0) {
            std::cout << "Processed " << order_book.get_trade_count() << " rows\n";
        }
    }

    metrics.stop(order_book.get_trade_count());

    std::cout << "\nSummary\n"
              << "Trades processed: " << order_book.get_trade_count() << '\n'
              << "Best bid: " << order_book.get_best_bid() << '\n'
              << "Best ask: " << order_book.get_best_ask() << '\n'
              << "Spread: " << order_book.get_spread() << '\n'
              << "Last price: " << order_book.get_last_price() << '\n'
              << "Rolling average (last 10): " << order_book.get_rolling_average(10) << '\n'
              << "VWAP (last 100): " << order_book.get_vwap() << '\n';

    metrics.print_summary();

    return 0;
}
