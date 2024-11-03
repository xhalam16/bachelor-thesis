#pragma once
#include "preprocessor/core/PreprocessingStrategy.hpp"
#include "scanner/core/LexAnalysisStrategy.hpp"

class PythonStrategy : public PreprocessingStrategy, public LexAnalysisStrategy
{
public:
    virtual void process(std::string &code) override final;

    virtual const TokenRegexMappingType get_regex_mapping() const override final;
};
