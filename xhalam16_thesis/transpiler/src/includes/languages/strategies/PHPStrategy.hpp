/**
 * @file PHPStrategy.hpp
 * @brief Header file for the PHPStrategy class
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#pragma once
#include "preprocessor/PreprocessingStrategy.hpp"
#include "scanner/LexAnalysisStrategy.hpp"
#include "parser/ParsingStrategy.hpp"
#include "semantics/SemanticStrategy.hpp"
#include "code_generator/CodeGenStrategy.hpp"
#include "core/LanguageStrategy.hpp"
#include <string>
#include <regex>

/**
 * @class PHPStrategy
 * @extends LanguageStrategy
 *
 * @brief Strategy class for processing PHP code
 *
 * @details This class implements the strategy for processing PHP code, including
 *          preprocessing, lex analysis, parsing, semantic analysis, and code generation.
 */
class PHPStrategy : public LanguageStrategy<PHPTokenType>
{

    // ************** PRIVATE HELPER METHODS **************//

    /**
     * @brief Removes PHP tags from provided content
     *
     * @param content The content to be processed
     */
    void remove_php_tags(std::string &content);

    /**
     * @brief Reads the _PHP_ content from the provided file
     *
     * @param php_file_path The path to the PHP file
     *
     * @return The PHP content of the file
     */
    std::string get_php_content(const std::string &php_file_path);

    /**
     * @brief Helper function, extracts PHP code from php tags
     *
     * @param content The content to get the PHP code from
     *
     * @return The PHP code extracted from the content
     */
    void extract_php_code(std::string &content);

    /**
     * @brief Validates the PHP tags in the provided content
     *
     * @param content The content to be validated
     *
     * @return true if the PHP tags are valid, false otherwise
     */
    bool validate_php_tags(std::string &content);

    /**
     * @brief Merges chunks of PHP code into a single PHP tag
     *
     * @note Within a provided content
     *
     * @param content The content to be processed
     *
     */
    void merge_php_tags(std::string &content);

    /**
     * @brief Checks if the provided tag is an opening PHP tag
     *
     * @param tag The tag to be checked
     *
     * @return Truthy value indicating if the tag is an opening PHP tag
     *
     * @note inline
     */
    inline bool is_opening_php_tag(const std::string &tag)
    {
        return tag == "<?php" || tag == "<?";
    }

    /**
     * @brief Constant for the PHP code include pattern
     * @note static, inline
     */
    inline static const std::string PHP_INCLUDE_PATTERN = std::string("require\\s*(?:\"([^\"]*?\\.php)\"") + std::string("|") + std::string("'([^']*?\\.php)\')\\s*;");

    /**
     * @brief Constant for the PHP tag pattern
     * @note Used for regexes
     * @note static, inline
     */
    inline static const std::string PHP_TAG_PATTERN = "<\\?php|<\\?|\\?>";

    /**
     * @brief Expand PHP include (`require`) directives in the provided content
     *
     * @param content The content to be processed
     * @param include_regex The regex pattern that matches the include directives
     *
     * @note Modifies the content in place
     *
     */
    void expand_includes(std::string &content, const std::regex &include_regex);

public:
    /**
     * @brief Default constructor for the PHPStrategy class
     *
     * @note defaulted
     */
    PHPStrategy() = default;

    // ************** PREPROCESSING STRATEGY OVERRIDES **************//
    /**
     * @brief Implements the process method from the PreprocessingStrategy class (interface)
     *
     * @note Language specific function for Preprocessing specific strategy
     */
    virtual void process(std::string &code) override final;

    // ************** LEXICAL ANALYSIS STRATEGY OVERRIDES **************//
    /**
     * @brief Implements the get_regex_mapping method from the LexAnalysisStrategy class (interface)
     *
     * @note Language specific function for Lexical analysis strategy
     *
     * @details Defines language specific lexems using regexes
     */
    virtual const TokenRegexMappingType<PHPTokenType> get_regex_mapping() const override final;

    /**
     * @brief Implements the handle_indentation method from the LexAnalysisStrategy class (interface)
     *
     * @note Language specific function for Lexical analysis strategy
     *
     * @details Indicates if we should treat indentation as a token
     */
    virtual bool handle_indentation() const override final;

    /**
     * @brief Implements the change_token_type method from the LexAnalysisStrategy class (interface)
     *
     * @note Language specific function for Lexical analysis strategy
     *
     * @details Changes the token type based on the peeked token type
     *
     * @note This is no-op for PHP, since we don't have any special cases
     * @note Modifies the token type in place
     */
    virtual void change_token_type(PHPTokenType &type, PHPTokenType peek) const override final;

    // ************** PARSING STRATEGY OVERRIDES **************//

    /**
     * @brief Implements the get_parsing_grammar method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the parsing grammar for the PHP language
     */
    virtual const Grammar get_parsing_grammar() const override final;

    /**
     * @brief Implements the get_expression_grammar method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the expression grammar for the PHP language
     */
    virtual const Grammar get_expression_grammar() const override final;

    /**
     * @brief Implements the get_precedence_table method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the precedence table for the PHP language
     */
    virtual const PrecedenceTable get_precedence_table() const override final;

    /**
     * @brief Implements the get_expression_end_marker method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the _default_ expression end marker for the PHP language
     */
    virtual const std::string get_expression_end_marker() const override final;

    // ************** SEMANTIC STRATEGY OVERRIDES **************//

    /**
     * @brief Implements the get_semantic_actions_instance method from the SemanticStrategy class (interface)
     *
     * @note Language specific function for Semantic strategy
     *
     * @details Provides the class instance that performs semantic actions for the PHP language
     */
    virtual SemanticActions *get_semantic_actions_instance() const override final;

    /**
     * @brief Implements the get_semantic_ast_actions_instance method from the SemanticStrategy class (interface)
     *
     * @note Language specific function for Semantic strategy
     *
     * @details Provides the class instance that performs AST actions (building + table filling) for the PHP language
     */
    virtual SemanticASTactions *get_semantic_ast_actions_instance() const override final;

    // ************** CODE GENERATION STRATEGY OVERRIDES **************//

    /**
     * @brief Implements the get_code_generator method from the CodeGenStrategy class (interface)
     *
     * @note Language specific function for Code generation strategy
     *
     * @details Provides the code generator instance for the PHP language
     */
    virtual CodeGenerator *get_code_generator(const std::string &output_file) override final;
};

// ************** END OF CLASS PHPStrategy **************//
