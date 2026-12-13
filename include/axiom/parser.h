#ifndef AXIOM_PARSER_H
#define AXIOM_PARSER_H

#include <vector>
#include "context.h"
#include "lexer.h"

namespace axiom
{
    class Parser
    {
    private:
        CompilationUnit &context;
        size_t pos = 0;

        Token &peek(uint32_t pos) const;

    public:
        Parser(CompilationUnit &context) : context(context)
        {
            context.ast.reserve(context.tokens.size());
        }
        uint32_t add_node(const Node &);
        uint32_t parse_and();
        uint32_t parse_or();
        uint32_t parse_not();
        uint32_t parse_primary_bool();
        uint32_t parse_comparison();
        NodeKind parse_op();
        uint32_t parse_value();
        uint32_t parse();
    };
} // namespace axiom

#endif