#pragma once
#include "preprocessor/PreprocessingStrategy.hpp"
#include "scanner/LexAnalysisStrategy.hpp"
#include "parser/ParsingStrategy.hpp"

class PythonStrategy : public PreprocessingStrategy,
                       public LexAnalysisStrategy<PythonTokenType>,
                       public ParsingStrategy
{
public:
    virtual void process(std::string &code) override final;

    virtual const TokenRegexMappingType<PythonTokenType> get_regex_mapping() const override final;

    virtual const Grammar get_parsing_grammar() const override final;

    virtual const Grammar get_expression_grammar() const override final;

    virtual const PrecedenceTable get_precedence_table() const override final;
};
