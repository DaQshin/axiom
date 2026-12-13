#pragma once

#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>

struct BenchResult
{
    double median_mb_s;
    double max_mb_s;
    double ns_per_item;
    double million_items_s;
    size_t item_count;
};

template <typename Fn>
BenchResult measure_throughput(size_t input_bytes, int warmup_runs, int timed_trials, Fn &&fn)
{

    for (int i = 0; i < warmup_runs; i++)
    {
        fn();
    }

    std::vector<double> durations_sec;
    durations_sec.reserve(timed_trials);
    size_t item_count = 0;

    for (int i = 0; i < timed_trials; i++)
    {
        auto start = std::chrono::steady_clock::now();
        item_count = fn();
        std::chrono::duration<double> end = std::chrono::steady_clock::now() - start;
        durations_sec.push_back(end.count());
    }

    sort(durations_sec.begin(), durations_sec.end());
    const double median_sec = durations_sec[timed_trials / 2];
    const double min_sec = durations_sec.front();
    const double mb = static_cast<double>(input_bytes) / (1024.0 * 1024.0);

    return {
        mb / median_sec,
        mb / min_sec,
        (median_sec * 1e9) / static_cast<double>(item_count),
        (static_cast<double>(item_count) / 1e6) / median_sec,
        item_count};
}

inline void print_csv_row(std::string_view stage_name, size_t input_bytes, const BenchResult &res)
{
    std::cout << std::fixed << std::setprecision(2)
              << stage_name << " , "
              << (static_cast<double>(input_bytes) / (1024.0 * 1024.0)) << " , "
              << res.item_count << " , "
              << res.median_mb_s << " , "
              << res.max_mb_s << " , "
              << res.million_items_s << " , "
              << res.ns_per_item << "\n";
}