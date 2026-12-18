#include "../test_utils.h"

TEST_CASE("END token at the end of lexical analysis")
{
    auto tokens = get_tokens("age >= 1");
    REQUIRE_FALSE(tokens.empty());
    CHECK(tokens.back().type == TK::END);
}

TEST_CASE("empty statements")
{
    auto tokens = get_tokens("");
    REQUIRE_FALSE(tokens.empty());
    CHECK(tokens.back().type == TK::END);

    tokens = get_tokens("\t");
    REQUIRE_FALSE(tokens.empty());
    CHECK(tokens.back().type == TK::END);
}

TEST_CASE("number of tokens emitted in lexical analysis")
{
    auto tokens = get_tokens("age >= 1");
    CHECK(tokens.size() == 4);
}

TEST_CASE("lexer recognizes all token kinds")
{
    auto tokens = get_tokens("A == B != C < D <= E > F >= G AND H OR NOT (A)");

    map<string_view, TokenKind> expected = {
        {"A", TK::IDENTIFIER},
        {"==", TK::EQUAL_EQUAL},
        {"B", TK::IDENTIFIER},
        {"!=", TK::NOT_EQUAL},
        {"C", TK::IDENTIFIER},
        {"<", TK::LESS},
        {"D", TK::IDENTIFIER},
        {"<=", TK::LESS_EQUAL},
        {"E", TK::IDENTIFIER},
        {">", TK::GREATER},
        {"F", TK::IDENTIFIER},
        {">=", TK::GREATER_EQUAL},
        {"G", TK::IDENTIFIER},
        {"AND", TK::AND},
        {"H", TK::IDENTIFIER},
        {"OR", TK::OR},
        {"NOT", TK::NOT},
        {"(", TK::LEFT_PAREN},
        {")", TK::RIGHT_PAREN}};
    for (auto &token : tokens)
    {
        string_view str = context.get_lexeme(token.span.offset, token.span.len);
        if (expected.find(str) != expected.end())
        {
            CHECK(expected[str] == token.type);
        }
    }
}

TEST_CASE("lexical analysis ordering")
{
    auto tokens = get_tokens("A == B != C < D");
    vector<TokenKind> expected_token_order = {TK::IDENTIFIER, TK::EQUAL_EQUAL, TK::IDENTIFIER, TK::NOT_EQUAL, TK::IDENTIFIER, TK::LESS, TK::IDENTIFIER};
    REQUIRE(tokens.size() == expected_token_order.size() + 1);
    for (int i = 0; i < (int)tokens.size() - 1; i++)
    {
        CHECK(tokens[i].type == expected_token_order[i]);
    }
}

TEST_CASE("Lexer rejects invalid input")
{
    CHECK_THROWS(get_tokens("1 > = A"));
    CHECK_THROWS(get_tokens("1 >== A"));
    CHECK_THROWS(get_tokens("1 + A"));
    CHECK_THROWS(get_tokens("1A"));
}

TEST_CASE("Lexer tracks token source spans")
{
    auto tokens = get_tokens("A == B != C < D");

    vector<pair<uint32_t, uint32_t>> expected = {
        {0, 1},
        {2, 2},
        {5, 1},
        {7, 2},
        {10, 1},
        {12, 1},
        {14, 1}};

    REQUIRE(tokens.size() == expected.size() + 1);

    for (size_t i = 0; i < expected.size(); ++i)
    {
        CHECK(tokens[i].span.offset == expected[i].first);
        CHECK(tokens[i].span.len == expected[i].second);
    }

    CHECK(tokens.back().type == TK::END);
}

TEST_CASE("keywords are case-sensitive and not prefix-matched")
{
    for (const char *s : {"ANDROID", "NOTE", "ORDER", "ANDY", "NOTNOT"})
        CHECK(get_tokens(s)[0].type == TK::IDENTIFIER);

    CHECK(get_tokens("and")[0].type == TK::AND);
}

TEST_CASE("identifier shapes")
{
    CHECK(get_tokens("a1")[0].type == TK::IDENTIFIER);
    CHECK(get_tokens("_x")[0].type == TK::IDENTIFIER);
    CHECK_THROWS(get_tokens("1a"));
}

TEST_CASE("invalid characters")
{
    CHECK_THROWS(get_tokens("a @ b"));
    CHECK_THROWS(get_tokens("a = b"));
    CHECK_THROWS(get_tokens("a ! b"));
    CHECK_THROWS(get_tokens("a & b"));
}

TEST_CASE("tokens without whitespace")
{
    auto t = get_tokens("(a)>=-5");
    vector<TK> expected = {TK::LEFT_PAREN, TK::IDENTIFIER, TK::RIGHT_PAREN,
                           TK::GREATER_EQUAL, TK::INTEGER, TK::END};
    REQUIRE(t.size() == expected.size());
    for (size_t i = 0; i < t.size(); ++i)
        CHECK(t[i].type == expected[i]);
    CHECK(t[4].value == -5);
}

TEST_CASE("other whitespace")
{
    CHECK(get_tokens("a\n==\r\nb").size() == 4);
}