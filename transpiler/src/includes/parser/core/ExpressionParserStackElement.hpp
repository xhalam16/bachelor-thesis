#pragma once
#include <string>

struct ExpressionParserStackElement
{
    enum class SymbolType
    {
        TERMINAL,
        NONTERMINAL,
        SHIFTER,
        END_MARKER
    };

    const void *data;
    SymbolType type;

    ExpressionParserStackElement(const void *data, SymbolType type);

    bool is_terminal() const;

    bool is_nonterminal() const;
    bool is_shifter() const;

    bool is_end_marker() const;

    std::string to_string() const;

    bool operator==(const ExpressionParserStackElement &other) const;

    bool operator!=(const ExpressionParserStackElement &other) const;
};
