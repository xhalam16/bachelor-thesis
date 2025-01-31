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

    std::string content;

    LexAnalysisStrategy<TokenType> *strategy;

    TokenRegexMappingType<TokenType> regex_mapping;

    void skip_whitespace();

public:
    Scanner(std::string &content, LexAnalysisStrategy<TokenType> *strategy = nullptr);

    Scanner();

    void set_strategy(LexAnalysisStrategy<TokenType> *strategy);

    void set_content(const std::string &content);

    void reset_content();

    ~Scanner() noexcept = default;

    Token<TokenType> next_token();
};

#include "../modules/scanner/Scanner.tpp"
