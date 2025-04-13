#pragma once
#include "parser/grammar/Grammar.hpp"
#include "parser/grammar/PrecedenceTable.hpp"
#include "utils/Utility.hpp"

class ParsingStrategy
{
public:
    virtual const Grammar get_parsing_grammar() const abstract;

    virtual const Grammar get_expression_grammar() const abstract;

    virtual const PrecedenceTable get_precedence_table() const abstract;

    virtual const std::string get_expression_end_marker() const abstract;

    virtual ~ParsingStrategy() noexcept = default;
};
