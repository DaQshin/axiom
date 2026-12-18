#include "axiom/lexer.h"

#include <string>
#include <string_view>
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

        consteval std::array<uint8_t, 256> make_char_table()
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

    void Scanner::tokenize(std::vector<Token> &out)
    {
        out.clear();
        size_t n = source.size();
        const char *data = source.data();
        size_t i = 0;

        out.reserve(n / 4 + 1);

        while (i < n)
        {
            const unsigned char c = static_cast<unsigned char>(data[i]);
            const uint8_t flags = CHAR_TABLE[c];
            const uint32_t col = static_cast<uint32_t>(i + 1);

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
                const uint32_t len = static_cast<uint32_t>(j - i);
                Token tok;
                tok.type = classify_tokens(data + i, len);
                tok.col = col;
                tok.span = {static_cast<uint32_t>(i), len};
                out.push_back(tok);
                i = j;
                continue;
            }

            // Integer literal
            const bool has_sign = (c == '-' || c == '+');
            if ((flags & DIGIT) ||
                (has_sign && (i + 1) < n && CHAR_TABLE[static_cast<unsigned char>(data[i + 1])] & DIGIT))
            {
                size_t j = has_sign ? i + 1 : i;
                const uint64_t limit = has_sign && c == '-' ? (uint64_t{1} << 63) : ((uint64_t{1} << 63) - 1);
                uint64_t mag = 0;
                while (j < n && CHAR_TABLE[static_cast<unsigned char>(data[j])] & DIGIT)
                {
                    const unsigned d = static_cast<unsigned>(data[j] - '0');
                    if (mag > (limit - d) / 10)
                        throw LexError("integer literal out of int64 range", col);
                    mag = mag * 10 + d;
                    j++;
                }

                if (j < n && (CHAR_TABLE[static_cast<unsigned char>(data[j])] & IDENT_START))
                    throw LexError("invalid number (letters after digits)", col);

                Token tok;
                tok.type = TokenKind::INTEGER;
                tok.col = col;
                tok.value = has_sign && c == '-' ? static_cast<int64_t>(uint64_t{0} - mag) : static_cast<int64_t>(mag);
                out.push_back(tok);
                i = j;
                continue;
            }

            // Operators
            const bool has_eq_next = ((i + 1) < n && data[i + 1] == '=');
            const uint32_t offset = static_cast<uint32_t>(i);
            Token tok;
            tok.col = col;
            switch (c)
            {
            case '(':
                tok.type = TokenKind::LEFT_PAREN;
                tok.span = {offset, 1};
                out.push_back(tok);
                i++;
                break;

            case ')':
                tok.type = TokenKind::RIGHT_PAREN;
                tok.span = {offset, 1};
                out.push_back(tok);
                i++;
                break;

            case '<':
                if (has_eq_next)
                {
                    tok.type = TokenKind::LESS_EQUAL;
                    tok.span = {offset, 2};
                    out.push_back(tok);
                    i += 2;
                }
                else
                {
                    tok.type = TokenKind::LESS;
                    tok.span = {offset, 1};
                    out.push_back(tok);
                    i++;
                }
                break;

            case '>':
                if (has_eq_next)
                {
                    tok.type = TokenKind::GREATER_EQUAL;
                    tok.span = {offset, 2};
                    out.push_back(tok);
                    i += 2;
                }
                else
                {
                    tok.type = TokenKind::GREATER;
                    tok.span = {offset, 1};
                    out.push_back(tok);
                    i++;
                }
                break;

            case '=':
                if (has_eq_next)
                {
                    tok.type = TokenKind::EQUAL_EQUAL;
                    tok.span = {offset, 2};
                    out.push_back(tok);
                    i += 2;
                    break;
                }
                throw LexError("invalid token: =", col);

            case '!':
                if (has_eq_next)
                {
                    tok.type = TokenKind::NOT_EQUAL;
                    tok.span = {offset, 2};
                    out.push_back(tok);
                    i += 2;
                    break;
                }
                throw LexError("invalid token: !", col);

            default:
                throw LexError(std::string("invalid token: ") + static_cast<char>(c), col);
            }
        }

        Token end_tok;
        end_tok.type = TokenKind::END;
        end_tok.col = static_cast<uint32_t>(n + 1);
        end_tok.span = {static_cast<uint32_t>(n), 0};
        out.push_back(end_tok);
    }

} // namespace axiom