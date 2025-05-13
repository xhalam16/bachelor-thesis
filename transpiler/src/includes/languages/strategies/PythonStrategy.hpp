/**
 * @file PythonStrategy.hpp
 * @brief Header file for the PythonStrategy class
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

/**
 * @class PythonStrategy
 * @extends LanguageStrategy
 *
 * @brief Strategy class for processing Python code
 *
 * @details This class implements the strategy for processing Python code, including
 *          preprocessing, lex analysis, parsing, semantic analysis, and code generation.
 */
class PythonStrategy : public LanguageStrategy<PythonTokenType>
{

private:
    /**
     * @brief Private helper function that checks if there is a new line character left of some character at given index within the content
     *
     * @note Skips whitespace characters when looking
     *
     * @param content The content to be processed
     * @param start_at The index to start searching from
     * @param spaces_skipped May be set to the number of spaces skipped
     *
     * @return Truthy value if there is, false otherwise
     */
    bool left_is_newline_skip_whitespace(const std::string &content, size_t start_at, size_t *spaces_skipped = nullptr) const;

    /**
     * @brief Private helper function that checks if there are only whitespace characters till the new line character
     *
     * @param content The content where to look for
     * @param start_at The index to start searching from
     * @param end_idx May be set to the index of the new line character, only if this function returns true, otherwise unchanged
     *
     *
     * @return Truthy value if there are only whitespace characters till the new line character, false otherwise
     *
     */
    bool is_only_whitespace_till_newline(const std::string &content, size_t start_at, size_t *end_idx = nullptr) const;

public:
    /**
     * @brief Default constructor for the PythonStrategy class
     *
     * @note defaulted
     */
    PythonStrategy() = default;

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
    virtual const TokenRegexMappingType<PythonTokenType> get_regex_mapping() const override final;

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
     */
    virtual void change_token_type(PythonTokenType &type, PythonTokenType peek) const override final;

    // ************** PARSING STRATEGY OVERRIDES **************//

    /**
     * @brief Implements the get_parsing_grammar method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the parsing grammar for the Python language
     */
    virtual const Grammar get_parsing_grammar() const override final;

    /**
     * @brief Implements the get_expression_grammar method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the expression grammar for the Python language
     */
    virtual const Grammar get_expression_grammar() const override final;

    /**
     * @brief Implements the get_precedence_table method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the precedence table for the Python language
     */
    virtual const PrecedenceTable get_precedence_table() const override final;

    /**
     * @brief Implements the get_expression_end_marker method from the ParsingStrategy class (interface)
     *
     * @note Language specific function for Parsing strategy
     *
     * @details Provides the _default_ expression end marker for the Python language
     */
    virtual const std::string get_expression_end_marker() const override final;

    // ************** SEMANTIC STRATEGY OVERRIDES **************//

    /**
     * @brief Implements the get_semantic_actions_instance method from the SemanticStrategy class (interface)
     *
     * @note Language specific function for Semantic strategy
     *
     * @details Provides the class instance that performs semantic actions for the Python language
     */
    virtual SemanticActions *get_semantic_actions_instance() const override final;

    /**
     * @brief Implements the get_semantic_ast_actions_instance method from the SemanticStrategy class (interface)
     *
     * @note Language specific function for Semantic strategy
     *
     * @details Provides the class instance that performs AST actions (building + table filling) for the Python language
     */
    virtual SemanticASTactions *get_semantic_ast_actions_instance() const override final;

    // ************** CODE GENERATION STRATEGY OVERRIDES **************//

    /**
     * @brief Implements the get_code_generator method from the CodeGenStrategy class (interface)
     *
     * @note Language specific function for Code generation strategy
     *
     * @details Provides the code generator instance for the Python language
     */
    virtual CodeGenerator *get_code_generator(const std::string &output_file) override final;
};
// ************** END OF FILE **************//
