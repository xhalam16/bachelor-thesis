#pragma once
#include <string>
#include "Token.hpp"
#include "TokenRegexMapping.hpp"

class Scanner
{

    unsigned line;
    unsigned current_pos;

    std::string content;

    const TokenRegexMappingType &regex_mapping;

    void skipWhitespace();

public:
    Scanner(const std::string &content, const TokenRegexMappingType &regex_mapping);

    Token nextToken();
};
