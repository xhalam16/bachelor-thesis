#pragma once
#include "scanner/token/TokenRegexMapping.hpp"
#include "utils/Utility.hpp"

template <typename TokenType>
class LexAnalysisStrategy
{
public:
    virtual const TokenRegexMappingType<TokenType> get_regex_mapping() const abstract;

    virtual bool handle_indentation() const abstract;

    virtual ~LexAnalysisStrategy() noexcept = default;
};
