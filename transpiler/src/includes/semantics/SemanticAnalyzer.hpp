/**
 * @file SemanticAnalyzer.hpp
 * @brief Header file for the SemanticAnalyzer class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include "SemanticStrategy.hpp"
#include "semantics/core/DataType.hpp"

/**
 * @class SemanticAnalyzer
 *
 * @brief Performs semantic analysis
 *
 * @note Calls related classes for AST building and semantic actions
 * @note Is controlled by the parser
 */
class SemanticAnalyzer
{

    SemanticActions *semantic_actions;

    SemanticASTactions *semantic_ast_actions;

    void semantic_build_ast(const Rule &r);

public:
    const AST &get_ast() const;

    SemanticAnalyzer(SemanticStrategy *semantic_strategy);

    void semantic_analysis(const Rule &r);

    void handle_comment(const Comment &comment);

    ~SemanticAnalyzer() noexcept;
};
