// #include "axiom/lexer.h"
// #include "axiom/context.h"
// #include "bench_utils.h"

// int main(int argc, char **argv)
// {
//     const std::string stage_name = (argc > 1) ? argv[1] : "unnamed_stage";

//     // ~20 MB predicate workload
//     const std::string pattern = "(user_age >= 18 AND account_balance != -500) OR NOT is_suspended == 1 ";
//     std::string source;
//     source.reserve(20 * 1024 * 1024);
//     while (source.size() < 20 * 1024 * 1024)
//     {
//         source += "OR";
//         source += pattern;
//     }

//     axiom::Scanner scanner(source);
//     std::vector<axiom::Token> out;
//     const BenchResult res = measure_throughput(source.size(), /*warmup=*/5, /*trials=*/25, [&]()
//                                                { scanner.tokenize(out);
//                                             return out.size(); });

//     print_csv_row("lexer_baseline", source.size(), res);
//     return 0;
// }
