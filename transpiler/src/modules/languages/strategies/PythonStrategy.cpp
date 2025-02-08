#include "languages/strategies/PythonStrategy.hpp"
#include <iostream>

void PythonStrategy::process(std::string &code)
{
    std::cout << "PythonStrategy::process" << std::endl;
}

const TokenRegexMappingType<PythonTokenType> PythonStrategy::get_regex_mapping() const
{
    return TokenRegexMappingType<PythonTokenType>();
}

const Grammar PythonStrategy::get_parsing_grammar() const
{
    return Grammar();
}

const Grammar PythonStrategy::get_expression_grammar() const
{
    return Grammar();
}

const PrecedenceTable PythonStrategy::get_precedence_table() const
{
    return PrecedenceTable();
}
