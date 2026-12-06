#include <iostream>
#include <vector>
#include <string>
#include "axiom/lexer.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "usage: " << argv[0] << " \"<expression>\"\n";
        return 2;
    }
    const std::string src = argv[1];

    try
    {
        axiom::Scanner s = axiom::Scanner(src);
        std::vector<axiom::Token> out;
        s.tokenize(out);
        for (const auto &t : out)
        {
            std::cout << "col " << t.col << "\t" << axiom::to_string(t.type);
            if (t.type == axiom::TokenKind::INTEGER)
                std::cout << "\t" << t.value;
            else if (t.type != axiom::TokenKind::END)
                std::cout << "\t" << t.lexeme;
            std::cout << "\n";
        }
    }
    catch (const axiom::LexError &e)
    {
        std::cerr << "error: " << e.what() << "\n  " << src << "\n  "
                  << std::string(e.col - 1, ' ') << "^\n";
        return 1;
    }
}