#pragma once
#include <string>
#include "token/Token.hpp"
#include "token/TokenRegexMapping.hpp"
#include "core/LexAnalysisStrategy.hpp"

template <typename TokenType>
class Scanner
{

    unsigned line;

    unsigned current_pos;

    const std::string &content;

    LexAnalysisStrategy<TokenType> *strategy;

    TokenRegexMappingType<TokenType> regex_mapping;

    void skip_whitespace();

public:
    Scanner(const std::string &content, LexAnalysisStrategy<TokenType> *strategy = nullptr);

    void set_strategy(LexAnalysisStrategy<TokenType> *strategy);

    ~Scanner() noexcept = default;

    Token<TokenType> next_token();
};

#include "../modules/scanner/Scanner.tpp"
