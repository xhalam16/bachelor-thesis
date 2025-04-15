#pragma once
#include "preprocessor/PreprocessingStrategy.hpp"
#include "scanner/LexAnalysisStrategy.hpp"
#include "parser/ParsingStrategy.hpp"
#include "semantics/SemanticStrategy.hpp"
#include "code_generator/CodeGenStrategy.hpp"
#include "core/BaseStrategy.hpp"
#include <string>
#include <regex>

class PHPStrategy : public PreprocessingStrategy,
                    public LexAnalysisStrategy<PHPTokenType>,
                    public ParsingStrategy,
                    public SemanticStrategy,
                    public CodeGenStrategy,
                    public BaseStrategy
{

    void remove_php_tags(std::string &content);

    std::string get_php_content(const std::string &php_file_path);

    void extract_php_code(std::string &content);

    bool validate_php_tags(std::string &content);

    void merge_php_tags(std::string &content);

    inline bool is_opening_php_tag(const std::string &tag)
    {
        return tag == "<?php" || tag == "<?";
    }

    inline static const std::string PHP_INCLUDE_PATTERN = std::string("include\\s*(?:\"([^\"]*?\\.php)\"") + std::string("|") + std::string("'([^']*?\\.php)\')\\s*;");

    inline static const std::string PHP_TAG_PATTERN = "<\\?php|<\\?|\\?>";

    void expand_includes(std::string &content, const std::regex &include_regex);

public:
    PHPStrategy() = default;

    virtual void process(std::string &code) override final;

    virtual const TokenRegexMappingType<PHPTokenType> get_regex_mapping() const override final;

    virtual bool handle_indentation() const override final;

    virtual const Grammar get_parsing_grammar() const override final;

    virtual const Grammar get_expression_grammar() const override final;

    virtual const PrecedenceTable get_precedence_table() const override final;

    virtual const std::string get_expression_end_marker() const override final;

    virtual SemanticActions *get_semantic_actions_instance() const override final;

    virtual SemanticASTactions *get_semantic_ast_actions_instance() const override final;

    virtual CodeGenerator *get_code_generator(const std::string &output_file) override final;
};
