#pragma once
#include "core/SemanticActions.hpp"

class PHPSemanticActions : public SemanticActions
{

protected:
    virtual bool is_variable(const AST_Node *expression) override final;

    virtual bool is_object_property(const AST_Node *expression) override final;

    virtual bool is_array_element(const AST_Node *expression) override final;

    virtual void semantic_assign(const AST_Node *expression) override final;

    virtual void semantic_function_def(const AST_Node *definition) override final;

    virtual DType determine_type(DataType left, DataType right, const std::string &op) const override final;

    virtual DType determine_type(DataType operand, const std::string &op) const override final;

    bool is_assign_op(const std::string &op) const;

    bool is_relational_op(const std::string &op) const;

    bool is_logical_op(const std::string &op) const;

    void ensure_only_in_function();

    void perform_global_statement(const AST_Node *var);

    void semantic_return(const AST_Node *return_stmt);

    void semantic_global(const AST_Node *global_stmt);

    bool has_previous_sibling_of_lhs(const AST_Node *expression);

public:
    PHPSemanticActions() = default;

    // Its a constant reference to a constant pointer
    virtual void perform_semantic_action(const AST_Node *const &determinant) override final;

    virtual ~PHPSemanticActions() override = default;
};
