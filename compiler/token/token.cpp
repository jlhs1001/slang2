#include "token.h"

namespace Slang {
    enum TokenKind {
        // literals
        TK_NUM = 0,
        TK_STRING,
        TK_FLOAT,
        TK_BOOL,

        // keywords
        TK_FN,
        TK_FOR,
        TK_WHILE,
        TK_IF
    };

    std::map<TokenKind, std::string> tk_to_str_table = {
        {TK_NUM, "number"},
        {TK_STRING, "string"},
        {TK_FLOAT, "float"},
        {TK_BOOL, "bool"},

        {TK_FN, "fn"},
        {TK_FOR, "for"},
        {TK_WHILE, "while"},
        {TK_IF, "if"}
    };
};