#pragma once

#include <cstddef>
#include <deque>

class OrderBook {
public:
    void add_trade(double price, double quantity, bool is_buy);

    double get_best_bid() const;
    double get_best_ask() const;
    double get_spread() const;
    double get_last_price() const;
    double get_rolling_average(int n) const;
    double get_vwap() const;
    std::size_t get_trade_count() const;

private:
    struct Trade {
        double price;
        double quantity;
    };

    static constexpr std::size_t max_trades = 100;

    double best_bid_ = 0.0;
    double best_ask_ = 0.0;
    std::deque<Trade> trades_;
    std::size_t trade_count_ = 0;
    bool buy_cross_warning_logged_ = false;
    bool sell_cross_warning_logged_ = false;
};