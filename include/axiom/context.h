#ifndef AXIOM_CONTEXT_H
#define AXIOM_CONTEXT_H

#include "lexer.h"
#include "ast.h"
#include <vector>
#include <string_view>

namespace axiom
{

    struct CompilationUnit
    {
        std::vector<Token> tokens;
        std::vector<Node> ast;
        std::string_view source;

        [[nodiscard]] constexpr std::string_view get_lexeme(uint32_t offset, uint32_t len) const noexcept
        {
            return source.substr(offset, len);
        }
    };

} // namespace axiom

#endif