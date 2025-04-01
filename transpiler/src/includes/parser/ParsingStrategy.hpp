#pragma once
#include "parser/grammar/Grammar.hpp"
#include "parser/grammar/PrecedenceTable.hpp"

class ParsingStrategy
{
public:
    virtual const Grammar get_parsing_grammar() const = 0;

    virtual const Grammar get_expression_grammar() const = 0;

    virtual const PrecedenceTable get_precedence_table() const = 0;

    virtual const std::string get_expression_end_marker() const = 0;

    virtual ~ParsingStrategy() noexcept = default;
};
