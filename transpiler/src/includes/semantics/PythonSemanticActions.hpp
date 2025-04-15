#pragma once

#include "core/SemanticActions.hpp"

class PythonSemanticActions : public SemanticActions
{

    virtual bool is_loop(const AST_Node *node) const override final;

    virtual bool is_void_return_type(const AST_Node *return_type) const override final;

    // virtual void semantic_function_def(const AST_Node *definition) override final;

    virtual void semantic_method_def(const AST_Node *definition) override final;

    // virtual void semantic_function_call(const AST_Node *call, FunctionSymbolTable *existing_function_table = nullptr) override final;

    // virtual void validate_function_call_args(const AST_Node *call, const FunctionSymbolData *func_data, const FunctionSymbolTable *func_table) override final;
    virtual size_t get_method_args_offset() override final;

    // virtual void semantic_if_statement(const AST_Node *if_stmt) override final;

    virtual void semantic_for_loop(const AST_Node *for_loop) override final;

    virtual void add_builtin_features() override final;

    virtual DType determine_type(const DataType &left, const DataType &right, const std::string &op, bool strict_assign = false) const override final;

    virtual DType determine_type(const DataType &operand, const std::string &op) const override final;

    virtual bool is_this(const AST_Node *expression) const override final;

    virtual bool is_operator_new(const std::string &op) const override final;

    virtual bool is_pure_assign_op(const std::string &op) const override final;

    virtual bool is_assign_op(const std::string &op) const override final;

    virtual bool is_relational_op(const std::string &op) const override final;

    virtual bool is_logical_op(const std::string &op) const override final;

    virtual bool is_arithmetic_op(const std::string &op) const override final;

    // virtual std::unordered_set<DataType> validate_object_chain(const AST_Node *object_chain) override final;

    // virtual std::unordered_set<DataType> validate_array_access(const AST_Node *array_access) override final;

    virtual std::string get_ctor_name() const override final;

    void perform_function_call_transformation(const AST_Node *call, const FunctionSymbolTable *func_table) override final;

    void semantic_ctor(const AST_Node *ctor);

public:
    PythonSemanticActions();

    // Its a constant reference to a constant pointer
    virtual void perform_semantic_action(const AST_Node *const &determinant) override final;
};
