#ifndef AXIOM_PARSER_H
#define AXIOM_PARSER_H

#include <vector>
#include "context.h"
#include "lexer.h"

namespace axiom
{

    class ParseError : public std::runtime_error
    {

    public:
        size_t col;
        ParseError(const std::string &msg, size_t c) : std::runtime_error(msg + " at column " + std::to_string(c)), col(c) {}
    };

    class Parser
    {
    private:
        CompilationUnit &context;
        uint32_t pos = 0;

        Token &peek(uint32_t pos) const;
        uint32_t add_node(const Node &);
        uint32_t parse_and();
        uint32_t parse_or();
        uint32_t parse_not();
        uint32_t parse_comparison();
        uint32_t parse_primary();
        NodeKind parse_op();

    public:
        Parser(CompilationUnit &context);
        uint32_t parse();
    };
} // namespace axiom

#endif