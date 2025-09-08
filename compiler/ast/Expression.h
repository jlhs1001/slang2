#ifndef SLANG_EXPRESSION_H
#define SLANG_EXPRESSION_H

#include "compiler/token/token.h"

namespace Slang {
    enum class ExpressionKind {
        Literal,
        Identifier,
        Unary,
        Binary,
        Grouping,
        Call,
    };

    struct Expression {
        ExpressionKind kind;
        unsigned int line = 0;
        unsigned int column = 0;

        virtual ~Expression() = default;

    protected:
        Expression(ExpressionKind kind, unsigned int line, unsigned int column)
            : kind(kind), line(line), column(column) {}

        Expression(const Expression&) = delete;
        Expression& operator=(const Expression&) = delete;
        Expression(Expression&&) = default;
        Expression& operator=(Expression&&) = default;
    };
}

#endif // SLANG_EXPRESSION_H