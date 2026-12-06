#ifndef AXIOM_LEXER_H
#define AXIOM_LEXER_H

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace axiom
{

    enum class TokenKind
    {
        LEFT_PAREN,
        RIGHT_PAREN,
        NOT_EQUAL,
        EQUAL_EQUAL,
        GREATER,
        GREATER_EQUAL,
        LESS_EQUAL,
        LESS,

        IDENTIFIER,
        INTEGER,
        NOT,
        AND,
        OR,
        END
    };

    struct Token
    {
        TokenKind type;
        std::string_view lexeme;
        int64_t value = 0;
        size_t col;
    };

    class LexError : public std::runtime_error
    {

    public:
        size_t col;
        LexError(const std::string &msg, size_t c) : std::runtime_error(msg + " at column " + std::to_string(c)), col(c) {}
    };

    class Scanner
    {
        size_t start_pos = 0;
        size_t current_pos = 0;
        std::string_view source;

    public:
        explicit Scanner(std::string_view source) : source(source) {}
        void tokenize(std::vector<Token> &out);
    };

    std::string to_string(TokenKind);

} // namespace axiom

#endif