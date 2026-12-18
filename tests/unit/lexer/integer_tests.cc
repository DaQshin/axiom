#include "../test_utils.h"

TEST_CASE("integer bound")
{
    CHECK((get_tokens("-9223372036854775808")[0].value == INT64_MIN));
    CHECK((get_tokens("9223372036854775807")[0].value == INT64_MAX));
}

TEST_CASE("negative integer")
{

    CHECK(get_tokens("a > -5")[2].value == -5);
    CHECK(get_tokens("a > -5")[2].type == TokenKind::INTEGER);
    CHECK_THROWS(get_tokens("- 5"));
}

TEST_CASE("positive integer")
{

    auto tokens = get_tokens("+5");
    REQUIRE(tokens.size() == 2);
    CHECK(tokens[0].type == TokenKind::INTEGER);
    CHECK(tokens[0].value == 5);
    CHECK(get_tokens("a > 5")[2].value == 5);
    CHECK(get_tokens("+5")[0].type == TokenKind::INTEGER);
    CHECK_THROWS(get_tokens("+ 5"));
}

TEST_CASE("check signedness")
{
    CHECK_THROWS(get_tokens("--10"));
    CHECK_THROWS(get_tokens("-+10"));
}

TEST_CASE("integer correctness")
{
    CHECK(get_tokens("000838")[0].value == 838);
    CHECK(get_tokens("000838")[0].type == TK::INTEGER);
    CHECK(get_tokens("-000838")[0].value == -838);
    CHECK(get_tokens("-000838")[0].type == TK::INTEGER);
    CHECK(get_tokens("00-0838")[0].type == TK::INTEGER);
    CHECK(get_tokens("0000")[0].value == 0);
    CHECK_THROWS(get_tokens("000838-")[0]);
}

TEST_CASE("integer overflow")
{
    CHECK_THROWS(get_tokens("9223372036854775808"));
    CHECK_THROWS(get_tokens("-9223372036854775809"));
}

TEST_CASE("zero")
{
    CHECK(get_tokens("0")[0].value == 0);
    CHECK(get_tokens("-0")[0].value == 0);
    CHECK(get_tokens("+0")[0].value == 0);
}