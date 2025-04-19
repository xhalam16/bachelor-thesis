#pragma once
#include "SemanticStrategy.hpp"
#include "semantics/core/DataType.hpp"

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
