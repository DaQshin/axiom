#include <chrono>
#include <iostream>
#include <string>
#include "axiom/lexer.h"

int main()
{
    // 1. Build a realistic ~20 MB payload
    std::string pattern = "(user_age >= 18 AND account_balance != -500) OR NOT is_suspended == 1 ";
    std::string source;
    source.reserve(20 * 1024 * 1024);
    while (source.size() < 20 * 1024 * 1024)
    {
        source += pattern;
    }

    // 2. Warm-up run (populates CPU caches)
    axiom::Scanner warmup(source);
    auto sink = warmup.tokenize();

    // 3. Timed runs
    const int iterations = 20;
    auto start = std::chrono::steady_clock::now();

    size_t total_tokens = 0;
    for (int i = 0; i < iterations; ++i)
    {
        axiom::Scanner scanner(source);
        auto tokens = scanner.tokenize();
        total_tokens += tokens.size(); // Prevents compiler from optimizing away the call
    }

    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    double total_mb = (static_cast<double>(source.size()) * iterations) / (1024.0 * 1024.0);
    double throughput = total_mb / elapsed.count();

    std::cout << "Tokens processed: " << total_tokens << "\n";
    std::cout << "Throughput: " << throughput << " MB/s\n";
    return 0;
}
