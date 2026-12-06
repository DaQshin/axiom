#include "axiom/lexer.h"

#include <cctype>
#include <string>
#include <array>

namespace axiom
{

    namespace
    {
        enum CharFlags : uint8_t
        {
            SPACE = 1 << 0,
            DIGIT = 1 << 1,
            IDENT_START = 1 << 2,
            IDENT_CONT = 1 << 3
        };

        constexpr std::array<uint8_t, 256> make_char_table()
        {
            std::array<uint8_t, 256> t{};
            t[' '] = t['\t'] = t['\n'] = t['\r'] = t['\v'] = t['\f'] = SPACE;
            for (char c = '0'; c <= '9'; c++)
                t[c] = DIGIT | IDENT_CONT;
            for (char c = 'A'; c <= 'Z'; c++)
                t[c] = IDENT_START | IDENT_CONT;
            for (char c = 'a'; c <= 'z'; c++)
                t[c] = IDENT_START | IDENT_CONT;
            t['_'] = IDENT_START | IDENT_CONT;
            return t;
        }

        constexpr auto CHAR_TABLE = make_char_table();

    } // namespace

    std::string to_string(TokenKind token_kind)
    {
        switch (token_kind)
        {
        case TokenKind::LEFT_PAREN:
            return "LEFT_PAREN";
        case TokenKind::RIGHT_PAREN:
            return "RIGHT_PAREN";
        case TokenKind::NOT_EQUAL:
            return "NOT_EQUAL";
        case TokenKind::EQUAL_EQUAL:
            return "EQUAL_EQUAL";
        case TokenKind::GREATER:
            return "GREATER";
        case TokenKind::GREATER_EQUAL:
            return "GREATER_EQUAL";
        case TokenKind::LESS_EQUAL:
            return "LESS_EQUAL";
        case TokenKind::LESS:
            return "LESS";
        case TokenKind::IDENTIFIER:
            return "IDENTIFIER";
        case TokenKind::INTEGER:
            return "INTEGER";
        case TokenKind::NOT:
            return "NOT";
        case TokenKind::AND:
            return "AND";
        case TokenKind::OR:
            return "OR";
        case TokenKind::END:
            return "END";
        }
        return "UNKNOWN";
    }

    inline TokenKind classify_tokens(const char *data, size_t len) noexcept
    {

        if (len == 2)
        {
            if ((data[0] | 0x20) == 'o' && (data[1] | 0x20) == 'r')
                return TokenKind::OR;
        }

        else if (len == 3)
        {
            if ((data[0] | 0x20) == 'a' && (data[1] | 0x20) == 'n' && (data[2] | 0x20) == 'd')
            {
                return TokenKind::AND;
            }
            if ((data[0] | 0x20) == 'n' && (data[1] | 0x20) == 'o' && (data[2] | 0x20) == 't')
            {
                return TokenKind::NOT;
            }
        }

        return TokenKind::IDENTIFIER;
    }

    std::string upper(std::string str)
    {
        for (char &ch : str)
        {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }

        return str;
    }

    void Scanner::tokenize(std::vector<Token> &out)
    {
        out.clear();
        size_t n = source.size();
        const char *data = source.data();
        size_t i = 0;

        while (i < n)
        {
            const unsigned char c = static_cast<unsigned char>(data[i]);
            const uint8_t flags = CHAR_TABLE[c];
            size_t col = i + 1;

            // Spaces, ignored
            if (flags & SPACE)
            {
                i++;
                continue;
            }

            // Identifiers and Keywords
            if (flags & IDENT_START)
            {
                size_t j = i;
                while (j < n && CHAR_TABLE[static_cast<unsigned char>(data[j])] & IDENT_CONT)
                    j++;
                const size_t len = j - i;
                TokenKind token_kind = classify_tokens(data + i, len);

                out.push_back({token_kind, std::string_view(data + i, len), 0, col});
                i = j;
                continue;
            }

            // Integer literal
            const bool has_neg = (c == '-');
            if ((flags & DIGIT) ||
                (has_neg && (i + 1) < n && CHAR_TABLE[static_cast<unsigned char>(data[i + 1])] & DIGIT))
            {
                size_t j = has_neg ? i + 1 : i;
                const uint64_t limit = has_neg ? (uint64_t{1} << 63) : ((uint64_t{1} << 63) - 1);
                uint64_t mag = 0;
                while (j < n && std::isdigit(static_cast<unsigned char>(source[j])))
                {
                    const unsigned d = static_cast<unsigned>(source[j] - '0');
                    if (mag > (limit - d) / 10)
                        throw LexError("integer literal out of int64 range", col);
                    mag = mag * 10 + d;
                    j++;
                }

                if (j < n && (flags & IDENT_START))
                    throw LexError("invalid number (letters after digits)", col);

                const int64_t value = has_neg ? static_cast<int64_t>(uint64_t{0} - mag) : static_cast<int64_t>(mag);
                const size_t len = j - i;
                out.push_back({TokenKind::INTEGER, std::string_view(data + i, len), value, col});
                i = j;
                continue;
            }

            // Operators
            const bool has_eq_next = ((i + 1) < n && source[i + 1] == '=');
            if (c == '=' && has_eq_next)
            {
                out.push_back({TokenKind::EQUAL_EQUAL, "==", 0, col});
                i += 2;
                continue;
            }

            if (c == '!' && has_eq_next)
            {
                out.push_back({TokenKind::NOT_EQUAL, "!=", 0, col});
                i += 2;
                continue;
            }

            if (c == '<' && has_eq_next)
            {
                out.push_back({TokenKind::LESS_EQUAL, "<=", 0, col});
                i += 2;
                continue;
            }

            if (c == '>' && has_eq_next)
            {
                out.push_back({TokenKind::GREATER_EQUAL, ">=", 0, col});
                i += 2;
                continue;
            }

            if (c == '>')
            {
                out.push_back({TokenKind::GREATER, ">", 0, col});
                i++;
                continue;
            }

            if (c == '<')
            {
                out.push_back({TokenKind::LESS, "<", 0, col});
                i++;
                continue;
            }

            if (c == ')')
            {
                out.push_back({TokenKind::RIGHT_PAREN, ")", 0, col});
                i++;
                continue;
            }

            if (c == '(')
            {
                out.push_back({TokenKind::LEFT_PAREN, "(", 0, col});
                i++;
                continue;
            }

            else
            {
                throw LexError(std::string("invalid token ") + static_cast<char>(c), col);
            }
        }

        out.push_back({TokenKind::END, "", 0, n + 1});
    }

} // namespace axiom