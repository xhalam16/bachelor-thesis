#pragma once
#include <string>
#include "token/Token.hpp"
#include "token/TokenRegexMapping.hpp"
#include "core/LexAnalysisStrategy.hpp"

class Scanner
{

    unsigned line;

    unsigned current_pos;

    const std::string &content;

    LexAnalysisStrategy *strategy;

    TokenRegexMappingType regex_mapping;

    void skip_whitespace();

public:
    Scanner(const std::string &content);

    void set_strategy(LexAnalysisStrategy *strategy);

    ~Scanner() noexcept = default;

    Token next_token();
};
