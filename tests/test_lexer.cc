#include <iostream>
#include <string>
#include <vector>
#include <string_view>
#include "axiom/lexer.h"
#include "axiom/context.h"

using namespace axiom;

static int failures = 0;
#define CHECK(cond)                                                                \
    do                                                                             \
    {                                                                              \
        if (!(cond))                                                               \
        {                                                                          \
            std::cerr << "FILE " << __FILE__ << ":" << __LINE__ << " " #cond "\n"; \
            failures++;                                                            \
        }                                                                          \
                                                                                   \
    } while (0);

std::vector<TokenKind> get_token_kinds(const std::string s)
{
    std::vector<TokenKind> kinds;
    Scanner sc(s);
    std::vector<Token> out;
    sc.tokenize(out);
    for (auto &token : out)
        kinds.push_back(token.type);
    return kinds;
}

std::vector<Token> get_tokens(std::string s)
{
    Scanner sc(s);
    std::vector<Token> out;
    sc.tokenize(out);
    return out;
}

bool throws_at(std::string s, size_t col)
{
    try
    {
        get_tokens(s);
    }
    catch (const LexError &e)
    {
        return e.col == col;
    }

    return false;
}

int main()
{
    using K = TokenKind;

    CHECK((
        get_token_kinds("latency_ms > 50 AND status == 200") == std::vector<K>{
                                                                    K::IDENTIFIER,
                                                                    K::GREATER,
                                                                    K::INTEGER,
                                                                    K::AND,
                                                                    K::IDENTIFIER,
                                                                    K::EQUAL_EQUAL,
                                                                    K::INTEGER,
                                                                    K::END}))
    CHECK((get_token_kinds("a>1 a<1 a<=1 a>=1 a==1 a!=1").size() == 6 * 3 + 1))

    {
        auto t = get_tokens(">= <= == != > <");
        CHECK((t[0].type == K::GREATER_EQUAL && t[1].type == K::LESS_EQUAL &&
               t[2].type == K::EQUAL_EQUAL && t[3].type == K::NOT_EQUAL &&
               t[4].type == K::GREATER && t[5].type == K::LESS));
    }

    {
        CompilationUnit context;
        std::string source = "not a == 1 or b == 2 And c == 3";
        auto tokens = get_tokens(source);
        context.tokens = tokens;
        context.source = source;
        CHECK(tokens[0].type == K::NOT && tokens[4].type == K::OR && tokens[8].type == K::AND);
        CHECK(context.get_lexeme(tokens[1].span.offset, tokens[1].span.len) == "a");
    }

    {
        auto t = get_tokens("ab > 12");
        CHECK(t[0].col == 1 && t[1].col == 4 && t[2].col == 6 && t[3].col == 8);
    }

    CHECK((get_token_kinds("(a > 1)") == std::vector<K>{
                                             K::LEFT_PAREN,
                                             K::IDENTIFIER,
                                             K::GREATER,
                                             K::INTEGER,
                                             K::RIGHT_PAREN,
                                             K::END}));

    {
        CHECK((get_token_kinds("a < -5")[2] == K::INTEGER))
        CHECK((get_tokens("a < -5")[2].value == -5))
        CHECK((get_tokens("-9223372036854775808")[0].value == INT64_MIN))
        CHECK((get_tokens("9223372036854775807")[0].value == INT64_MAX))
        CHECK((get_tokens("a < -5")[2].value == -5))
        CHECK(throws_at("9223372036854775808", 1));
        CHECK(throws_at("a > -9223372036854775809", 5));
    }

    CHECK((get_token_kinds("") == std::vector<K>{K::END}));
    CHECK((get_token_kinds("   \t ") == std::vector<K>{K::END}));

    {
        CHECK(throws_at("a @ 1", 3));
        CHECK(throws_at("a = 1", 3));
        CHECK(throws_at("a ! 1", 3));
        CHECK(throws_at("a > 5x", 5));
        CHECK(throws_at("a - 1", 3));
    }

    CHECK((get_token_kinds("a >> 5") == std::vector<K>{
                                            K::IDENTIFIER,
                                            K::GREATER,
                                            K::GREATER,
                                            K::INTEGER,
                                            K::END}));

    if (failures == 0)
        std::cout << "all lexer tests passed\n";
    return failures == 0 ? 0 : 1;
}
