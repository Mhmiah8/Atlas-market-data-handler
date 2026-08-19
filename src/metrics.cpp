#include "metrics.h"

#include <iomanip>
#include <iostream>

void Metrics::start() {
    start_time_ = Clock::now();
    has_finished_ = false;
}

void Metrics::stop(std::size_t trade_count) {
    end_time_ = Clock::now();
    total_processing_time_ = end_time_ - start_time_;
    trade_count_ = trade_count;
    has_finished_ = true;
}

void Metrics::print_summary() const {
    const double milliseconds =
        std::chrono::duration<double, std::milli>(total_processing_time_).count();
    const double microseconds_per_trade =
        trade_count_ == 0
            ? 0.0
            : std::chrono::duration<double, std::micro>(total_processing_time_).count() /
                  static_cast<double>(trade_count_);
    const double seconds =
        std::chrono::duration<double>(total_processing_time_).count();
    const double trades_per_second =
        trade_count_ == 0 || seconds == 0.0
            ? 0.0
            : static_cast<double>(trade_count_) / seconds;

    std::cout << "\nMetrics\n"
              << "Total trades processed: " << trade_count_ << '\n'
              << std::fixed << std::setprecision(3)
              << "Total processing time: " << milliseconds << " ms\n"
              << "Average time per trade: " << microseconds_per_trade << " us\n"
              << "Trades per second: " << trades_per_second << '\n';
}