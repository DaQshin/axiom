#include "axiom/parser.h"
#include "axiom/context.h"

namespace axiom
{

    Token &Parser::peek(uint32_t pos) const
    {
        if (pos >= context.tokens.size())
            throw std::out_of_range("index exceeded number of tokens");

        return context.tokens[pos];
    }

    uint32_t Parser::add_node(const Node &node)
    {
        uint32_t index = static_cast<uint32_t>(context.ast.size());
        context.ast.push_back(node);
        return index;
    }

    uint32_t Parser::parse_value()
    {
        const Token &token = peek(pos);
        Node node{};
        if (token.type == TokenKind::IDENTIFIER)
        {
            node.kind = NodeKind::IDENTIFIER;
            node.token_idx = static_cast<uint32_t>(pos++);
        }
        else if (token.type == TokenKind::INTEGER)
        {
            node.kind = NodeKind::INTEGER;
            node.token_idx = static_cast<uint32_t>(pos++);
            node.value = token.value;
        }
        else
            throw LexError("expected integer or identifier", token.col);

        return add_node(node);
    }

    NodeKind Parser::parse_op()
    {
        const Token &token = peek(pos);
        switch (token.type)
        {
        case TokenKind::EQUAL_EQUAL:
            return NodeKind::EQUAL_EQUAL;
        case TokenKind::NOT_EQUAL:
            return NodeKind::NOT_EQUAL;
        case TokenKind::LESS:
            return NodeKind::LESS;
        case TokenKind::LESS_EQUAL:
            return NodeKind::LESS_EQUAL;
        case TokenKind::GREATER:
            return NodeKind::GREATER;
        case TokenKind::GREATER_EQUAL:
            return NodeKind::GREATER_EQUAL;
        default:
            throw LexError("expected comparison operator", token.col);
        }
    }

    uint32_t Parser::parse_comparison()
    {
        uint32_t left = parse_value();
        NodeKind op_kind = parse_op();
        Node node{};
        node.kind = op_kind;
        node.token_idx = static_cast<uint32_t>(pos++);
        uint32_t right = parse_value();
        node.children = {left, right};
        return add_node(node);
    }

    uint32_t Parser::parse_primary_bool()
    {
        const Token &token = peek(pos);
        if (token.type == TokenKind::LEFT_PAREN)
        {
            pos++;
            uint32_t inner = parse_or();

            if (peek(pos).type != TokenKind::RIGHT_PAREN)
            {
                throw LexError("missing matching parantheses", peek(pos).col);
            }
            pos++;

            return inner;
        }
        return parse_comparison();
    }

    uint32_t Parser::parse_not()
    {
        if (peek(pos).type == TokenKind::NOT)
        {
            Node node{};
            node.kind = NodeKind::NOT;
            node.token_idx = static_cast<uint32_t>(pos++);
            node.children.right_child = parse_not();
            return add_node(node);
        }

        return parse_primary_bool();
    }

    uint32_t Parser::parse_and()
    {
        uint32_t left = parse_not();

        while (peek(pos).type == TokenKind::AND)
        {
            Node node{};
            node.kind = NodeKind::AND;
            node.token_idx = static_cast<uint32_t>(pos++);
            uint32_t right = parse_not();
            node.children = {left, right};
            left = add_node(node);
        }
        return left;
    }

    uint32_t Parser::parse_or()
    {
        uint32_t left = parse_and();

        while (peek(pos).type == TokenKind::OR)
        {
            Node node{};
            node.kind = NodeKind::OR;
            node.token_idx = static_cast<uint32_t>(pos++);
            uint32_t right = parse_and();
            node.children = {left, right};
            left = add_node(node);
        }

        return left;
    }

    uint32_t Parser::parse()
    {
        context.ast.clear();
        pos = 0;
        uint32_t root = parse_or();
        if (peek(pos).type != TokenKind::END)
        {
            throw LexError("unexpected trailing token", peek(pos).col);
        }
        return root;
    }

} // namespace axiom