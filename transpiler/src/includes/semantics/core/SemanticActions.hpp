#pragma once
#include "parser/ast/AST.hpp"
#include "semantics/core/DataType.hpp"
#include <stack>

class SemanticAnalyzer;

class SemanticActions
{

protected:
    SemanticAnalyzer &analyzer;

    bool in_function_block;

    virtual bool is_variable(const AST &expression) = 0;

    virtual bool is_object_property(const AST &expression) = 0;

    // This theoretically could be non-abstract, because it's the same for all languages
    virtual bool is_array_element(const AST &expression) = 0;

    bool is_assignable(const AST &expression);

public:
    SemanticActions(SemanticAnalyzer &analyzer);

    virtual ~SemanticActions() = default;

    virtual bool semantic_assign(const AST &ast) = 0;
};
