#include "../test_utils.h"

namespace
{
    vector<NK> kinds(const string &src)
    {
        parse_string(src);
        REQUIRE(context.ast.size() > 0);
        vector<NK> out;
        for (const Node &n : context.ast)
        {
            out.push_back(n.kind);
        }
        return out;
    }

    void check_invariants()
    {
        const auto &ast = context.ast;
        REQUIRE(!ast.empty());

        for (uint32_t i = 0; i < ast.size(); ++i)
        {
            const Node &n = ast[i];
            switch (n.kind)
            {
            case NK::IDENTIFIER:
            case NK::INTEGER:
                break;
            case NK::NOT:
                REQUIRE(n.children.right_child < i);
                break;
            default:
                REQUIRE(n.children.left_child < i);
                REQUIRE(n.children.right_child < i);
                break;
            }
        }

        vector<Node> out;
        postorder(out, static_cast<uint32_t>(ast.size() - 1));
        REQUIRE(out.size() == ast.size());
    }

    long error_col(const string &src)
    {
        try
        {
            parse_string(src);
        }
        catch (const ParseError &e)
        {
            return static_cast<long>(e.col);
        }
        return -1;
    }

    constexpr long COL_BASE = 1;
} // namespace

TEST_CASE("single operands")
{
    REQUIRE(kinds("a") == vector{NK::IDENTIFIER});
    check_invariants();

    REQUIRE(kinds("42") == vector{NK::INTEGER});
    REQUIRE(context.ast[0].value == 42);
    check_invariants();
}

TEST_CASE("sign adjacent to an identifier")
{
    auto t = get_tokens("a-5");
    REQUIRE(t.size() == 3);
    CHECK_THROWS_AS(parse_string("a-5"), ParseError);
}

TEST_CASE("associativity")
{
    SECTION("OR is left associative")
    {
        REQUIRE(kinds("a OR b OR c") == vector{NK::IDENTIFIER, NK::IDENTIFIER, NK::OR, NK::IDENTIFIER, NK::OR});
        check_invariants();
        const Node &root = context.ast.back();
        REQUIRE(context.ast[root.children.left_child].kind == NK::OR);
        REQUIRE(context.ast[root.children.right_child].kind == NK::IDENTIFIER);
    }

    SECTION("AND is left associative")
    {
        REQUIRE(kinds("a AND b AND c") == vector{NK::IDENTIFIER, NK::IDENTIFIER, NK::AND, NK::IDENTIFIER, NK::AND});
        check_invariants();
        const Node &root = context.ast.back();
        REQUIRE(context.ast[root.children.left_child].kind == NK::AND);
    }

    SECTION("long chains")
    {
        parse_string("a OR b or c OR d OR e");
        check_invariants();
        REQUIRE(context.ast.size() == 9);
    }
}

TEST_CASE("every comparison operator")
{
    const vector<pair<string, NK>> ops = {
        {"==", NK::EQUAL_EQUAL}, {"!=", NK::NOT_EQUAL}, {"<", NK::LESS}, {"<=", NK::LESS_EQUAL}, {">", NK::GREATER}, {">=", NK::GREATER_EQUAL}};

    for (const auto &[text, kind] : ops)
    {
        DYNAMIC_SECTION("operator " << text)
        {
            REQUIRE(kinds("a " + text + " 1") == vector{NK::IDENTIFIER, NK::INTEGER, kind});
            check_invariants();
        }
    }
}

TEST_CASE("comparisons are non-associative")
{
    REQUIRE_THROWS_AS(parse_string("a < b < c"), ParseError);
    REQUIRE_THROWS_AS(parse_string("a == b == c"), ParseError);
}

TEST_CASE("malformed input")
{
    SECTION("empty and whitespace-only")
    {
        REQUIRE_THROWS_AS(parse_string(""), ParseError);
        REQUIRE_THROWS_AS(parse_string("   "), ParseError);
    }

    SECTION("dangling operators")
    {
        REQUIRE_THROWS_AS(parse_string("a AND "), ParseError);
        REQUIRE_THROWS_AS(parse_string("a or"), ParseError);
        REQUIRE_THROWS_AS(parse_string("== a"), ParseError);
        REQUIRE_THROWS_AS(parse_string("a =="), ParseError);
        REQUIRE_THROWS_AS(parse_string("not"), ParseError);
        REQUIRE_THROWS_AS(parse_string("and a"), ParseError);
    }

    SECTION("two operands in a row")
    {
        REQUIRE_THROWS_AS(parse_string("a b"), ParseError);
        REQUIRE_THROWS_AS(parse_string("1 2"), ParseError);
    }

    SECTION("two operators in a row")
    {
        REQUIRE_THROWS_AS(parse_string("a and or b"), ParseError);
        REQUIRE_THROWS_AS(parse_string("a == == b"), ParseError);
    }

    SECTION("error columns")
    {
        REQUIRE(error_col("a b") == COL_BASE + 2);
        REQUIRE(error_col("a and") == COL_BASE + 5);
    }
}

TEST_CASE("integers")
{
    SECTION("boundaries")
    {
        parse_string("0");
        REQUIRE(context.ast[0].value == 0);

        parse_string("9223372036854775807");
        REQUIRE(context.ast[0].value == INT64_MAX);
    }

    SECTION("overflow is an error, not silent wraparound")
    {
        REQUIRE_THROWS(parse_string("9223372036854775808"));
        REQUIRE_THROWS(parse_string("99999999999999999999999"));
    }
}

TEST_CASE("whitespace does not change the tree")
{
    REQUIRE(kinds("a and b") == kinds("a   and\tb"));
    REQUIRE(kinds("a==b") == kinds("a == b"));
    REQUIRE(kinds("(a)or(b)") == kinds("a or b"));
}

TEST_CASE("keywords are not matched as prefixes of identifiers")
{
    for (const char *name : {"android", "note", "order", "notes", "andy", "ornot"})
    {
        DYNAMIC_SECTION(name)
        {
            REQUIRE(kinds(name) == vector{NK::IDENTIFIER});
            check_invariants();
        }
    }

    REQUIRE(kinds("android and order") == vector{NK::IDENTIFIER, NK::IDENTIFIER, NK::AND});
}

TEST_CASE("parser follows grammar")
{
    parse_string("NOT ((age >= -9223372036854775808) AND (salary <= 9223372036854775807) OR (10 == department_id)) AND ((score != 0) OR NOT ((experience < 5) AND (rating > 3))) OR ((100 <= threshold) AND (max_limit >= min_limit) OR (5 > 2))");

    std::vector<NodeKind>
        expected = {
            NK::IDENTIFIER, NK::INTEGER, NK::GREATER_EQUAL,
            NK::IDENTIFIER, NK::INTEGER, NK::LESS_EQUAL,
            NK::AND,
            NK::INTEGER, NK::IDENTIFIER, NK::EQUAL_EQUAL,
            NK::OR,
            NK::NOT,

            NK::IDENTIFIER, NK::INTEGER, NK::NOT_EQUAL,
            NK::IDENTIFIER, NK::INTEGER, NK::LESS,
            NK::IDENTIFIER, NK::INTEGER, NK::GREATER,
            NK::AND,
            NK::NOT,
            NK::OR,

            NK::AND,

            NK::INTEGER, NK::IDENTIFIER, NK::LESS_EQUAL,
            NK::IDENTIFIER, NK::IDENTIFIER, NK::GREATER_EQUAL,
            NK::AND,
            NK::INTEGER, NK::INTEGER, NK::GREATER,
            NK::OR,

            NK::OR};

    REQUIRE(expected.size() == context.ast.size());
    for (int i = 0; i < (int)expected.size(); i++)
    {
        CHECK(expected[i] == context.ast[i].kind);
    }
}

TEST_CASE("check AST node correctness")
{
    parse_string("a AND 4 >= y");
    vector<NodeKind> expected_kinds = {NK::IDENTIFIER, NK::INTEGER, NK::IDENTIFIER, NK::GREATER_EQUAL, NK::AND};
    vector<uint32_t> expected_token_idx = {0, 2, 4, 3, 1};
    REQUIRE(context.ast.size() == expected_kinds.size());
    for (int i = 0; i < (int)expected_kinds.size(); i++)
    {
        CHECK(context.ast[i].kind == expected_kinds[i]);
        CHECK(context.ast[i].token_idx == expected_token_idx[i]);
    }

    CHECK(context.ast[1].value == 4);
}

TEST_CASE("reconstruct tokens sequence from ast")
{
    string source = "a AND 4 >= y";

    parse_string(source);
    auto tokens = get_tokens(context.source);
    vector<Node> out;
    postorder(out, 4);

    REQUIRE(out.size() == tokens.size() - 1);
}
