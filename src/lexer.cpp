#include "axiom/lexer.h"

#include <cctype>
#include <string>
#include <iostream>

namespace axiom
{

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

    bool is_ident_start(unsigned char c)
    {
        return std::isalpha(c) || c == '_';
    }

    bool is_ident_char(unsigned char c)
    {
        return std::isalnum(c) || c == '_';
    }

    std::string upper(std::string str)
    {
        for (char &ch : str)
        {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }

        return str;
    }

    std::vector<Token> Scanner::tokenize()
    {
        std::vector<Token> out;
        size_t n = source.size();
        size_t i = 0;

        while (i < n)
        {
            const char c = source[i];
            size_t col = i + 1;

            // Spaces, ignored
            if (std::isspace(static_cast<unsigned char>(c)))
            {
                i++;
                continue;
            }

            // Identifiers and Keywords
            if (is_ident_start(static_cast<unsigned char>(c)))
            {
                size_t j = i;
                while (j < n && is_ident_char(source[j]))
                    j++;
                std::string token = source.substr(i, j - i);
                token = upper(token);
                TokenKind token_kind;
                if (token == "AND")
                    token_kind = TokenKind::AND;
                else if (token == "OR")
                    token_kind = TokenKind::OR;
                else if (token == "NOT")
                    token_kind = TokenKind::NOT;
                else
                {
                    token_kind = TokenKind::IDENTIFIER;
                    token = source.substr(i, j - i);
                }
                out.push_back({token_kind, token, 0, col});
                i = j;
                continue;
            }

            // Integer literal
            const bool has_neg = (c == '-');
            if (std::isdigit(static_cast<unsigned char>(c)) ||
                (has_neg && (i + 1) < n && std::isdigit(static_cast<unsigned char>(source[i + 1]))))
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

                if (j < n && is_ident_start(source[j]))
                    throw LexError("invalid number (letters after digits)", col);

                const int64_t value = has_neg ? static_cast<int64_t>(uint64_t{0} - mag) : static_cast<int64_t>(mag);
                out.push_back({TokenKind::INTEGER, source.substr(i, j - i), value, col});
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
                throw LexError(std::string("invalid token ") + c, col);
            }
        }

        out.push_back({TokenKind::END, "", 0, n + 1});
        return out;
    }

} // namespace axiom