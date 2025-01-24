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
