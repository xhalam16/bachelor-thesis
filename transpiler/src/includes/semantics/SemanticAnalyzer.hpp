#pragma once
#include "SemanticStrategy.hpp"
#include "semantics/core/DataType.hpp"

// private inheritance because we don't want to expose the methods of these classes
class SemanticAnalyzer
{

    SemanticActions *semantic_actions;

    SemanticASTactions *semantic_ast_actions;

public:
    const AST &get_ast() const;

    DataType infer_type(const AST &expression) const;

    SemanticAnalyzer(SemanticStrategy *semantic_strategy);

    void semantic_build_ast(const Rule &r);

    bool semantic_analysis(const Rule &rule, const AST &ast);
};
