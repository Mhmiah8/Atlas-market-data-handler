#include "order_book.h"

#include <algorithm>
#include <iostream>

void OrderBook::add_trade(double price, double quantity, bool is_buy) {
    if (is_buy) {
        if (best_ask_ != 0.0 && price > best_ask_) {
            if (!buy_cross_warning_logged_) {
                std::cerr << "Warning: ignoring buy trades above best ask\n";
                buy_cross_warning_logged_ = true;
            }
        } else {
            best_bid_ = std::max(best_bid_, price);
        }
    } else {
        if (best_bid_ != 0.0 && price < best_bid_) {
            if (!sell_cross_warning_logged_) {
                std::cerr << "Warning: ignoring sell trades below best bid\n";
                sell_cross_warning_logged_ = true;
            }
        } else {
            best_ask_ = best_ask_ == 0.0 ? price : std::min(best_ask_, price);
        }
    }

    trades_.push_back({price, quantity});
    ++trade_count_;
    if (trades_.size() > max_trades) {
        trades_.pop_front();
    }
}

double OrderBook::get_best_bid() const {
    return best_bid_;
}

double OrderBook::get_best_ask() const {
    return best_ask_;
}

double OrderBook::get_spread() const {
    if (best_bid_ == 0.0 || best_ask_ == 0.0 || best_bid_ > best_ask_) {
        return 0.0;
    }

    return best_ask_ - best_bid_;
}

double OrderBook::get_last_price() const {
    return trades_.empty() ? 0.0 : trades_.back().price;
}

double OrderBook::get_rolling_average(int n) const {
    if (n <= 0 || trades_.empty()) {
        return 0.0;
    }

    const auto count = std::min<std::size_t>(static_cast<std::size_t>(n), trades_.size());
    double total = 0.0;
    for (auto trade = trades_.end() - static_cast<std::ptrdiff_t>(count); trade != trades_.end(); ++trade) {
        total += trade->price;
    }

    return total / static_cast<double>(count);
}

double OrderBook::get_vwap() const {
    if (trades_.empty()) {
        return 0.0;
    }

    double total_value = 0.0;
    double total_quantity = 0.0;
    for (const Trade& trade : trades_) {
        total_value += trade.price * trade.quantity;
        total_quantity += trade.quantity;
    }

    return total_quantity == 0.0 ? 0.0 : total_value / total_quantity;
}

std::size_t OrderBook::get_trade_count() const {
    return trade_count_;
}