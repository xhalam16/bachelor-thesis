#pragma once
#include "core/SemanticActions.hpp"

class PHPSemanticActions : public SemanticActions
{

protected:
    virtual bool is_variable(const AST &expression) override final;

    virtual bool is_object_property(const AST &expression) override final;

    virtual bool is_array_element(const AST &expression) override final;

public:
    PHPSemanticActions() = default;

    virtual void perform_semantic_action(const Rule &rule) override final;

    virtual ~PHPSemanticActions() override = default;

    virtual bool semantic_assign(const AST &ast) override final;
};
