#pragma once
#include "core/SemanticActions.hpp"
#include "core/SemanticASTactions.hpp"
#include "parser/grammar/Rule.hpp"
#include "utils/Utility.hpp"

class SemanticStrategy
{
public:
    virtual SemanticActions *get_semantic_actions_instance() const abstract;

    virtual SemanticASTactions *get_semantic_ast_actions_instance() const abstract;

    virtual ~SemanticStrategy() noexcept = default;
};
