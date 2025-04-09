#pragma once
#include "SemanticStrategy.hpp"
#include "semantics/core/DataType.hpp"

// private inheritance because we don't want to expose the methods of these classes
class SemanticAnalyzer
{

    SemanticActions *semantic_actions;

    SemanticASTactions *semantic_ast_actions;

    void semantic_build_ast(const Rule &r);

public:
    const AST &get_ast() const;

    SemanticAnalyzer(SemanticStrategy *semantic_strategy);

    bool semantic_analysis(const Rule &r);

    void handle_comment(const Comment &comment);
};
