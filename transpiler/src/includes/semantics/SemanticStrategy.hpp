#pragma once
#include "core/SemanticActions.hpp"
#include "parser/grammar/Rule.hpp"
#include "parser/ast/AST.hpp"

using SemanticActionType = bool (SemanticActions::*)(const AST &);
using RuleSemanticActionMapping = std::pair<Rule, SemanticActionType>;

class SemanticStrategy
{
public:
    virtual const std::vector<RuleSemanticActionMapping> get_rule_semantic_actions() const = 0;

    virtual ~SemanticStrategy() noexcept = default;
};
