/**
 * @file SemanticStrategy.hpp
 * @brief Header file for the SemanticStrategy interface
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include "core/SemanticActions.hpp"
#include "core/SemanticASTactions.hpp"
#include "parser/grammar/Rule.hpp"
#include "utils/Utility.hpp"

/**
 * @interface SemanticStrategy
 * @brief Interface for semantic strategy specific operations
 * @note Defines specific strategy methods for performing semantic analysis that are language-specific
 */
class SemanticStrategy
{
public:
    virtual SemanticActions *get_semantic_actions_instance() const abstract;

    virtual SemanticASTactions *get_semantic_ast_actions_instance() const abstract;

    virtual ~SemanticStrategy() noexcept = default;
};
