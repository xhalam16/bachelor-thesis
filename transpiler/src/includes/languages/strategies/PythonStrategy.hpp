#pragma once
#include "preprocessor/PreprocessingStrategy.hpp"
#include "scanner/LexAnalysisStrategy.hpp"
#include "parser/ParsingStrategy.hpp"
#include "semantics/SemanticStrategy.hpp"
#include "code_generator/CodeGenStrategy.hpp"
#include "core/BaseStrategy.hpp"

class PythonStrategy : public PreprocessingStrategy,
                       public LexAnalysisStrategy<PythonTokenType>,
                       public ParsingStrategy,
                       public SemanticStrategy,
                       public CodeGenStrategy,
                       public BaseStrategy
{
public:
    PythonStrategy() = default;

    virtual void process(std::string &code) override final;

    virtual const TokenRegexMappingType<PythonTokenType> get_regex_mapping() const override final;

    virtual bool handle_indentation() const override final;

    virtual const Grammar get_parsing_grammar() const override final;

    virtual const Grammar get_expression_grammar() const override final;

    virtual const PrecedenceTable get_precedence_table() const override final;

    virtual const std::string get_expression_end_marker() const override final;

    virtual SemanticActions *get_semantic_actions_instance() const override final;

    virtual SemanticASTactions *get_semantic_ast_actions_instance() const override final;

    virtual CodeGenerator *get_code_generator(const std::string &output_file) override final;
};
