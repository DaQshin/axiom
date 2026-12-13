#include "axiom/lexer.h"
#include "axiom/parser.h"
#include "bench_utils.h"

int main(int argc, char **argv)
{
    const std::string stage_name = (argc > 1) ? argv[1] : "unnamed_stage";

    // ~20 MB predicate workload
    const std::string pattern = "(user_age >= 18 AND account_balance != -500) OR NOT is_suspended == 1 ";
    std::string source;
    source.reserve(20 * 1024 * 1024);
    while (source.size() < 20 * 1024 * 1024 - 1)
    {
        source += pattern;
        source += " OR ";
    }

    source += pattern;

    std::vector<axiom::Token> out;

    axiom::Scanner scanner(source);
    scanner.tokenize(out);

    std::vector<axiom::Node> ast;
    axiom::CompilationUnit context;
    context.tokens = out;
    context.source = source;
    context.ast = ast;
    axiom::Parser parser(context);
    const BenchResult res = measure_throughput(source.size(), /*warmup=*/5, /*trials=*/25, [&]()
                                               { 
        parser.parse(); 
        asm volatile("" : : "g"(context.ast.data()) : "memory");
    return context.ast.size(); });

    print_csv_row("parser_baseline", source.size(), res);
    return 0;
}