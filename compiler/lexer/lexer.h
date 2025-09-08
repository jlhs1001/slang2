#ifndef SLANG_LEXER_H
#define SLANG_LEXER_H

#include <string>
#include "compiler/token/token.h"
#include "compiler/utils/color.h"

#define _DEBUG

namespace Slang {
    struct Lexer {
public:
        unsigned int line = 1;
        unsigned int column = 1;

        std::string source;
        size_t position = 0;

        Token result;

        Lexer(const std::string& source) {
            // ensure the source is null-terminated
            this->source = source + '\0';
            //  Lexer returns a generic error by default.
            //  This value is overwritten any time a valid
            //  token is encountered.
            this->result = Token{
                TokenKind::TK_ERROR,
                "Lexer error",
                line,
                column
            };
        }

        // Get the next token from the source code
        Token next_token() {
            // reset the result token to its initial state,
            //  which is to return a generic error.
            //  This value is overwritten any time a valid
            //  token is encountered.
            result = Token{
                TokenKind::TK_ERROR,
                "Lexer error",
                line,
                column
            };

            while (source[position] != '\0') {
                // cache current character
                char curr = this->source[this->position];

                // handle preceding whitespace
                if (is_whitespace(curr)) {
                    // increment line number on newline char
                    if (curr == '\n') {
                        line++;
                        column = 0;
                    }

                    // skip whitespace
                    this->position++;
                    column++;
                    continue;
                }

                if (std::find(single_char_tokens.begin(),
                                 single_char_tokens.end(),
                                 curr) != single_char_tokens.end()) {
                    // handle operators and single-char tokens
                    switch (curr) {
                    case '+':
                        result.kind = TokenKind::TK_ADD;
                        break;
                    case '-':
                        if (peek() == '>') {
                            // handle '->' token
                            result.kind = TokenKind::TK_ARROW;
                            advance();
                        } else {
                            result.kind = TokenKind::TK_SUB;
                        }
                        break;
                    case '*':
                        result.kind = TokenKind::TK_MUL;
                        break;
                    case '/':
                        result.kind = TokenKind::TK_DIV;
                        break;
                    case '(':
                        result.kind = TokenKind::TK_LPAREN;
                        break;
                    case ')':
                        result.kind = TokenKind::TK_RPAREN;
                        break;
                    case '{':
                        result.kind = TokenKind::TK_LBRACE;
                        break;
                    case '}':
                        result.kind = TokenKind::TK_RBRACE;
                        break;
                    case ',':
                        result.kind = TokenKind::TK_COMMA;
                        break;
                    case ';':
                        result.kind = TokenKind::TK_SEMICOLON;
                        break;
                    case '[':
                        result.kind = TokenKind::TK_LBRACK;
                        break;
                    case ']':
                        result.kind = TokenKind::TK_RBRACK;
                        break;
                    case '^':
                        result.kind = TokenKind::TK_POW;
                        break;
                    case '.':
                        result.kind = TokenKind::TK_DOT;
                        break;
                    case ':':
                        result.kind = TokenKind::TK_COLON;
                        break;
                    case '=':
                        if (peek() == '=') {
                            result.kind = TokenKind::TK_EQUALS_EQUALS;
                            advance();
                        } else {
                            result.kind = TokenKind::TK_EQUALS;
                        }
                        break;
                    case '<':
                        if (peek() == '=') {
                            result.kind = TokenKind::TK_LESS_EQUALS;
                            advance();
                        } else {
                            result.kind = TokenKind::TK_LESS;
                        }
                        break;
                    case '>':
                        if (peek() == '=') {
                            result.kind = TokenKind::TK_GREATER_EQUALS;
                            advance();
                        } else {
                            result.kind = TokenKind::TK_GREATER;
                        }
                        break;
                    }

                    result.lexeme = std::string(1, curr);
                    advance();

                    result.line = line;
                    result.column = column;
                    return result;
                }

                // handle keyword
                if (is_alpha(curr)) {
                    return handle_keyword();
                }

                // handle numeric literal
                if (is_numeric(curr) || curr == '-' || curr == '.') {
                    return handle_numeric_literal();
                }


                this->position++;
                this->column++;
            }

            // if we reach here, we've hit the end of the source
            result.kind = TokenKind::TK_EOF;
            result.line = line;
            result.column = column;
            return result;
        }
        /* handlers */
        Token handle_keyword() {
            std::string lexeme = "";
            while (is_alpha(source[position]) || source[position] == '_') {
                lexeme += source[position];
                position++;
                column++;
            }
            result.lexeme = lexeme;

            switch (result.lexeme[0]) {
            case 'f':
                if (result.lexeme == "fn") {
                    result.kind = TokenKind::TK_FN;
                    break;
                } else if (result.lexeme == "for") {
                    result.kind = TokenKind::TK_FOR;
                    break;
                } else if (result.lexeme == "float") {
                    result.kind = TokenKind::TK_FLOAT;
                    break;
                }
            case 'w':
                if (result.lexeme == "while") {
                    result.kind = TokenKind::TK_WHILE;
                    break;
                }
            case 'i':
                if (result.lexeme == "if") {
                    result.kind = TokenKind::TK_IF;
                    break;
                }
            case 'b':
                if (result.lexeme == "bool") {
                    result.kind = TokenKind::TK_BOOL;
                    break;
                }
            case 's':
                if (result.lexeme == "string") {
                    result.kind = TokenKind::TK_STRING;
                    break;
                }
            case 'n':
                if (result.lexeme == "number") {
                    result.kind = TokenKind::TK_NUM;
                    break;
                }
            default:
                return handle_identifier();
            }

            result.line = line;
            result.column = column;
            return result;
        }

        Token handle_identifier() {
            result.kind = TokenKind::TK_IDENTIFIER;
            result.line = line;
            result.column = column;
            column += result.lexeme.length();
            return result;
        }

        Token handle_numeric_literal() {
            std::string lexeme = "";

            bool is_floating_point = false;

            while (is_numeric(source[position]) || source[position] == '.') {
                lexeme += source[position];

                if (source[position] == '.') {
                    if (is_floating_point) {
                        // floating point already found, thus the '.' is extraneous
                        //  and should be rejected.
                        std::cout << Color::fg_red("[slang lexer error]") << std::endl
                            << get_current_line() << std::endl
                            << padding(column - 1) << "^ Floats may only have one decimal point." << std::endl;
                        
                        result.kind = TokenKind::TK_ERROR;
                        result.line = line;
                        result.column = column;
                        break;
                    }
                    is_floating_point = true;
                }

                position++;
                column++;
            }

            // set type of result; either float or int
            result.kind = is_floating_point
                ? TokenKind::TK_LIT_FLOAT
                : TokenKind::TK_LIT_NUM;
            
            result.lexeme = lexeme;
            result.line = line;
            result.column = column;

            return result;
        }

        void advance() {
            if (source[position] != '\0') {
                position++;
                column++;
            }
        }

        char peek() {
            return source[position + 1];
        }

        /* debug */
        void log_lexer_state() {
            std::cout << Color::fg_blue("[Lexer] ") << Color::fg_yellow("curr: '")
                        << Color::fg_green(std::string(1, this->source[position])) << Color::fg_yellow("'")
                        << Color::fg_yellow(", pos: ") << Color::fg_green(std::to_string(this->position))
                        << Color::fg_yellow(", line: ") << Color::fg_green(std::to_string(this->line))
                        << Color::fg_yellow(", column: ") << Color::fg_green(std::to_string(this->column))
                        << std::endl;
        }

        std::string get_current_line() {
            size_t start = position;
            // Find the start of the current line
            while (start > 0 && source[start - 1] != '\n') {
            --start;
            }
            size_t end = position;
            // Find the end of the current line
            while (source[end] != '\0' && source[end] != '\n') {
            ++end;
            }
            return source.substr(start, end - start);
        }

        /* static helper functions */
private:
        static bool is_alpha(char ch) {
            return 'a' <= ch && ch <= 'z' || 'A' <= ch && ch <= 'Z';
        }

        static bool is_numeric(char ch) {
            return '0' <= ch && ch <= '9';
        }

        static bool is_alnum(char ch) {
            return is_alpha(ch) || is_numeric(ch);
        }

        static bool is_whitespace(char ch) {
            return ch == ' '
                || ch == '\n'
                || ch == '\t';
        }
    };
}

#endif // SLANG_LEXER_H