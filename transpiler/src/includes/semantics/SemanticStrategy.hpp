#pragma once
#include "core/SemanticActions.hpp"
#include "core/SemanticASTactions.hpp"
#include "parser/grammar/Rule.hpp"

class SemanticStrategy
{
public:
    virtual SemanticActions *get_semantic_actions_instance() const = 0;

    virtual SemanticASTactions *get_semantic_ast_actions_instance() const = 0;

    virtual ~SemanticStrategy() noexcept = default;
};
