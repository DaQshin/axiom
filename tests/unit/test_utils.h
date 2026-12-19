#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <catch2/catch_test_macros.hpp>
#include "axiom/lexer.h"
#include "axiom/ast.h"
#include "axiom/parser.h"
#include "axiom/context.h"
#include <vector>
#include <string_view>
#include <map>
#include <iostream>
#include <optional>

using namespace std;
using namespace axiom;
using NK = NodeKind;
using TK = TokenKind;

inline static CompilationUnit context{};

inline void update_context(optional<string_view> source = nullopt, optional<vector<Token>> tokens = nullopt, optional<vector<Node>> ast = nullopt)
{
    if (source)
        context.source = move(*source);
    if (tokens)
        context.tokens = move(*tokens);
    if (ast)
        context.ast = move(*ast);
}

inline vector<Token> get_tokens(string source)
{
    vector<Token> tokens;
    context.source = source;
    Scanner scanner(context.source);
    scanner.tokenize(tokens);
    context.tokens = tokens;
    return tokens;
}

inline void parse_string(string str)
{
    context.source = str;
    get_tokens(context.source);
    Parser parser(context);
    parser.parse();
}

inline void postorder(vector<Node> &out, uint32_t idx)
{
    const Node &node = context.ast[idx];

    switch (node.kind)
    {
    case NK::IDENTIFIER:
    case NK::INTEGER:
        out.push_back(node);
        break;
    case NK::NOT:
        out.push_back(node);
        postorder(out, node.children.right_child);
        break;
    default:
        postorder(out, node.children.left_child);
        out.push_back(node);
        postorder(out, node.children.right_child);
        break;
    }
}

#endif