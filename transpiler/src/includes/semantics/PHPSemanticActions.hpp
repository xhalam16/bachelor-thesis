#pragma once
#include "core/SemanticActions.hpp"

class PHPSemanticActions : public SemanticActions
{

protected:
    virtual bool is_variable(const AST_Node *expression) const override final;

    virtual bool is_object_property(const AST_Node *expression) const override final;

    virtual bool is_array_element(const AST_Node *expression) override final;

    virtual void semantic_assign(const AST_Node *expression) override final;

    virtual void semantic_function_def(const AST_Node *definition) override final;

    virtual void semantic_method_def(const AST_Node *definition) override final;

    virtual void semantic_function_call(const AST_Node *call, FunctionSymbolTable *existing_function_table = nullptr) override final;

    virtual void semantic_try_catch_finally(const AST_Node *try_catch_finally) override final;

    virtual void semantic_if_statement(const AST_Node *if_stmt) override final;

    virtual void semantic_for_loop(const AST_Node *for_loop) override final;

    virtual void semantic_foreach_loop(const AST_Node *foreach_loop) override final;

    virtual void add_builtin_features() override final;

    virtual DType determine_type(DataType left, DataType right, const std::string &op, bool strict_assign = false) const override final;

    virtual DType determine_type(DataType operand, const std::string &op) const override final;

    virtual bool is_this(const AST_Node *expression) const override final;

    bool is_assign_op(const std::string &op) const;

    bool is_relational_op(const std::string &op) const;

    bool is_logical_op(const std::string &op) const;

    void ensure_only_in_function();

    void perform_global_statement(const AST_Node *var);

    void semantic_return(const AST_Node *return_stmt);

    void semantic_global(const AST_Node *global_stmt);

    void semantic_class_def(const AST_Node *class_def);

    void semantic_throw(const AST_Node *throw_stmt);

    void semantic_echo(const AST_Node *echo_stmt);

    bool has_previous_sibling_of_lhs(const AST_Node *expression);

    virtual std::unordered_set<DataType> validate_object_chain(const AST_Node *object_chain) override;

    virtual std::unordered_set<DataType> validate_array_access(const AST_Node *array_access) override;

    bool is_static_typed(const AST_Node *leftside) const;

    bool semantic_condition(const AST_Node *condition);

    virtual bool is_loop(const AST_Node *node) const override final;

    virtual bool is_loop_block(const AST_Node *node) const override final;

    virtual bool is_return(const AST_Node *node) const override final;

    virtual bool is_if_statement(const AST_Node *node) const override final;

    virtual bool is_else_statement(const AST_Node *node) const override final;

    virtual bool is_void_return_type(const AST_Node *return_type) const override final;

public:
    PHPSemanticActions();

    // Its a constant reference to a constant pointer
    virtual void perform_semantic_action(const AST_Node *const &determinant) override final;

    virtual ~PHPSemanticActions() override = default;
};
