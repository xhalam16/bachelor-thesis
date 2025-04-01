#pragma once
#include "scanner/token/TokenRegexMapping.hpp"

template <typename TokenType>
class LexAnalysisStrategy
{
public:
    virtual const TokenRegexMappingType<TokenType> get_regex_mapping() const = 0;

    virtual bool handle_indentation() const = 0;

    virtual ~LexAnalysisStrategy() noexcept = default;
};
