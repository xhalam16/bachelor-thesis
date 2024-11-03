#pragma once
#include "scanner/token/TokenRegexMapping.hpp"

class LexAnalysisStrategy
{
public:
    virtual const TokenRegexMappingType get_regex_mapping() const = 0;

    virtual ~LexAnalysisStrategy() noexcept = default;
};
