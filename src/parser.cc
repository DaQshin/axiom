#include "axiom/parser.h"
#include "axiom/context.h"

#include <iostream>

namespace axiom
{
    namespace
    {
        bool is_comparison_op(TokenKind type)
        {
            return type == TokenKind::EQUAL_EQUAL || type == TokenKind::NOT_EQUAL ||
                   type == TokenKind::LESS || type == TokenKind::LESS_EQUAL ||
                   type == TokenKind::GREATER || type == TokenKind::GREATER_EQUAL;
        }

        static constexpr uint32_t MAX_NESTING_DEPTH = 256;
        uint32_t depth = 0;

        struct DepthGuard
        {
            uint32_t &depth;
            uint32_t col;

            explicit DepthGuard(uint32_t &depth, uint32_t col) : depth(depth), col(col)
            {
                if (depth >= MAX_NESTING_DEPTH)
                {
                    throw ParseError("maximum nesting depth reached", col);
                }
                depth++;
            }

            ~DepthGuard()
            {
                depth--;
            }
        };

    } // namespace

    Parser::Parser(CompilationUnit &context) : context(context) {}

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

    uint32_t Parser::parse_primary()
    {
        const Token &token = peek(pos);
        Node node{};
        if (token.type == TokenKind::LEFT_PAREN)
        {

            DepthGuard depth_guard(depth, token.col);
            pos++;
            uint32_t inner = parse_or();

            if (peek(pos).type != TokenKind::RIGHT_PAREN)
            {
                throw ParseError("missing matching parantheses", peek(pos).col);
            }
            pos++;

            return inner;
        }

        else if (token.type == TokenKind::IDENTIFIER)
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
            throw ParseError("expected identifier or integer", token.col);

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
            throw ParseError("expected comparison operator", token.col);
        }
    }

    uint32_t Parser::parse_comparison()
    {
        uint32_t left = parse_primary();
        const Token &token = peek(pos);
        if (is_comparison_op(token.type))
        {
            Node node{};
            node.kind = parse_op();
            node.token_idx = static_cast<uint32_t>(pos++);
            uint32_t right = parse_primary();

            if (context.ast[right].kind != NodeKind::IDENTIFIER &&
                context.ast[right].kind != NodeKind::INTEGER)
            {
                throw ParseError("expected identifier or integer operand", peek(pos - 1).col);
            }

            if (is_comparison_op(peek(pos).type))
            {
                throw ParseError("chained comparison is not allowed", peek(pos).col);
            }

            node.children = {left, right};
            return add_node(node);
        }

        return left;
    }

    uint32_t Parser::parse_not()
    {
        const Token &token = peek(pos);
        if (token.type == TokenKind::NOT)
        {
            DepthGuard depth_guard(depth, token.col);
            Node node{};
            node.kind = NodeKind::NOT;
            node.token_idx = static_cast<uint32_t>(pos++);
            uint32_t right = parse_not();
            node.children = {0, right};
            return add_node(node);
        }

        return parse_comparison();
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

        if (peek(0).type == TokenKind::END)
            throw ParseError("empty input", peek(0).col);

        context.ast.clear();
        context.ast.reserve(context.tokens.size());
        pos = 0;
        depth = 0;
        uint32_t root = parse_or();
        if (peek(pos).type != TokenKind::END)
        {
            throw ParseError("unexpected trailing token", peek(pos).col);
        }
        return root;
    }

} // namespace axiom