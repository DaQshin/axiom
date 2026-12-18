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

    inline std::string to_string(NodeKind token_kind)
    {
        switch (token_kind)
        {
        case NodeKind::NOT_EQUAL:
            return "NOT_EQUAL";
        case NodeKind::EQUAL_EQUAL:
            return "EQUAL_EQUAL";
        case NodeKind::GREATER:
            return "GREATER";
        case NodeKind::GREATER_EQUAL:
            return "GREATER_EQUAL";
        case NodeKind::LESS_EQUAL:
            return "LESS_EQUAL";
        case NodeKind::LESS:
            return "LESS";
        case NodeKind::IDENTIFIER:
            return "IDENTIFIER";
        case NodeKind::INTEGER:
            return "INTEGER";
        case NodeKind::NOT:
            return "NOT";
        case NodeKind::AND:
            return "AND";
        case NodeKind::OR:
            return "OR";
        }
        return "UNKNOWN";
    }
} // namespace axiom

#endif