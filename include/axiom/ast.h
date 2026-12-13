#ifndef AXIOM_AST_H
#define AXIOM_AST_H

#include "lexer.h"
#include <cstdint>

namespace axiom
{
    enum class NodeKind : uint8_t
    {
        OR,
        AND,
        NOT,
        EQUAL_EQUAL,
        NOT_EQUAL,
        LESS,
        LESS_EQUAL,
        GREATER,
        GREATER_EQUAL,
        IDENTIFIER,
        INTEGER,
        END
    };

    struct Node
    {
        NodeKind kind;
        uint32_t token_idx;
        union
        {
            int64_t value;
            struct
            {
                uint32_t left_child;
                uint32_t right_child;
            } children;
        };
    };
} // namespace axiom

#endif