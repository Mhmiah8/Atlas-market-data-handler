#pragma once

#include <chrono>
#include <cstddef>

class Metrics {
public:
    void start();
    void stop(std::size_t trade_count);
    void print_summary() const;

private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point start_time_;
    Clock::time_point end_time_;
    std::chrono::steady_clock::duration total_processing_time_{};
    std::size_t trade_count_ = 0;
    bool has_finished_ = false;
};