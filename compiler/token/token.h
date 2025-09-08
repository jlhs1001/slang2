#ifndef SLANG_COMPILER_TOKEN_H
#define SLANG_COMPILER_TOKEN_H

#include <map>
#include <string>
#include <vector>

namespace Slang {
    // kind of token
    enum TokenKind {
        // literal keywords
        // TODO: Rename 'num' to 'int'
        TK_NUM = 0,
        TK_STRING,
        TK_FLOAT,
        TK_BOOL,

        // keywords
        TK_FN,
        TK_FOR,
        TK_WHILE,
        TK_IF,

        // literals
        TK_LIT_NUM,
        TK_LIT_STRING,
        TK_LIT_FLOAT,
        TK_LIT_BOOL,

        // operators
        TK_ADD,
        TK_SUB,
        TK_MUL,
        TK_DIV,
        TK_POW,

        TK_LPAREN,   // (
        TK_RPAREN,   // )
        TK_LBRACE,   // {
        TK_RBRACE,   // }
        TK_COMMA,    // ,
        TK_SEMICOLON, // ;
        TK_COLON,     // :
        TK_DOT,       // .
        TK_ARROW,    // ->
        TK_LBRACK,   // [
        TK_RBRACK,   // ]

        TK_EQUALS,
        TK_EQUALS_EQUALS,
        TK_NOT_EQUALS,
        TK_LESS,
        TK_LESS_EQUALS,
        TK_GREATER,
        TK_GREATER_EQUALS,

        TK_AND,
        TK_NOT,
        TK_OR,

        // misc
        TK_IDENTIFIER,
        TK_ERROR,
        TK_EOF
    };

    // lookup table to provide readable names for the token kinds.
    std::map<TokenKind, std::string> tk_to_str_table = {
        {TK_NUM, "number"},
        {TK_STRING, "string"},
        {TK_FLOAT, "float"},
        {TK_BOOL, "bool"},

        {TK_LIT_NUM, "number literal"},
        {TK_LIT_STRING, "string literal"},
        {TK_LIT_FLOAT, "float literal"},
        {TK_LIT_BOOL, "bool literal"},
        

        {TK_FN, "fn"},
        {TK_FOR, "for"},
        {TK_WHILE, "while"},
        {TK_IF, "if"},
        {TK_IDENTIFIER, "identifier"},
        {TK_ERROR, "error"},
        {TK_EOF, "eof"},
        {TK_ADD, "+"},
        {TK_SUB, "-"},
        {TK_MUL, "*"},
        {TK_DIV, "/"},
        {TK_POW, "^"},
        {TK_AND, "and"},
        {TK_NOT, "not"},
        {TK_OR, "or"},
        {TK_LPAREN, "("},
        {TK_RPAREN, ")"},
        {TK_LBRACE, "{"},
        {TK_RBRACE, "}"},
        {TK_COMMA, ","},
        {TK_SEMICOLON, ";"},
        {TK_COLON, ":"},
        {TK_DOT, "."},
        {TK_ARROW, "->"},
        {TK_LBRACK, "["},
        {TK_RBRACK, "]"},
        {TK_EQUALS, "="},
        {TK_EQUALS_EQUALS, "=="},
        {TK_NOT_EQUALS, "!="},
        {TK_LESS, "<"},
        {TK_LESS_EQUALS, "<="},
        {TK_GREATER, ">"},
        {TK_GREATER_EQUALS, ">="},
    };

    std::vector<char> single_char_tokens = {
        '+', '-', '*', '/', '^', '(', ')', '{', '}', ',', ';', '[', ']', '.', ':', '=', '<', '>'
    };

    /*
    Token class represents a single token in the source code.
    */
    class Token {
    public:
        // kind of token
        TokenKind kind;

        // literal value of the token
        std::string lexeme;

        // debug info
        unsigned int line = 0;
        unsigned int column = 0;

        Token() : kind(TokenKind::TK_ERROR), lexeme("LexErr") {}

        Token(TokenKind kind, const std::string& lexeme, unsigned int line, unsigned int column)
            : kind(kind), lexeme(lexeme), line(line), column(column) {

        }
    };
}

#endif // SLANG_COMPILER_TOKEN_H