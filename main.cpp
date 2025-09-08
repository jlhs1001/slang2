#include <iostream>
#include "compiler/lexer/lexer.h"
#include "compiler/token/token.h"

int main() {
    using namespace Slang;

    // Token token(TokenKind::TK_NUM, "12", 1, 1);

    // std::cout << "Token kind: " << tk_to_str_table[token.kind] << std::endl;
    // std::cout << "Token lexeme: " << token.lexeme << std::endl;
    // std::cout << "Token line: " << token.line << std::endl;
    // std::cout << "Token column: " << token.column << std::endl;

    std::string source_code = "x = (23 + 33) * 4";
    Lexer lexer(source_code);

    Token tk = lexer.next_token();

    std::cout << tk_to_str_table[tk.kind] << std::endl;

    while (tk.kind != TokenKind::TK_ERROR && tk.kind != TokenKind::TK_EOF) {
        std::cout << Color::fg_blue("[Lexer] ") << Color::fg_yellow(tk_to_str_table[tk.kind]) << " '" << tk.lexeme << "' at ("
                  << tk.line << ", " << tk.column << ")" << std::endl;
        tk = lexer.next_token();
    }

    return 0;
}