#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <catch2/catch_test_macros.hpp>
#include "axiom/lexer.h"
#include "axiom/context.h"
#include <vector>
#include <string_view>
#include <map>
#include <iostream>

using namespace std;
using namespace axiom;
using TK = TokenKind;

inline CompilationUnit context{};

inline void update_context(string &source, vector<Token> &tokens)
{
    context.source = source;
    context.tokens = tokens;
}

inline vector<Token> get_tokens(string source)
{
    vector<Token> tokens;
    Scanner scanner(source);
    scanner.tokenize(tokens);
    update_context(source, tokens);
    return tokens;
}

#endif