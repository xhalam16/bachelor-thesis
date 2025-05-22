
/**
 * @file PythonSemanticActions.hpp
 * @brief Header file for the PythonSemanticActions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once

#include "core/SemanticActions.hpp"

/**
 * @class PythonSemanticActions
 *
 * @extends SemanticActions
 *
 * @brief Class for performing semantic actions in Python
 */
class PythonSemanticActions : public SemanticActions
{

    virtual bool is_loop(const AST_Node *node) const override final;

    virtual bool is_division_op(const std::string &op) const override final;

    virtual bool is_void_return_type(const AST_Node *return_type) const override final;

    virtual void semantic_method_def(const AST_Node *definition) override final;

    virtual size_t get_method_args_offset() override final;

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

    virtual std::string get_ctor_name() const override final;

    void perform_function_call_transformation(const AST_Node *call, const FunctionSymbolTable *func_table) override final;

    virtual void language_specific_function_call_check(const AST_Node *call) const override final;

    virtual void language_specific_unary_op_handler(const AST_Node *unary_op) override final;

    virtual void language_specific_statement_handler(const AST_Node *statement) override final;

    void semantic_ctor(const AST_Node *ctor);

public:
    PythonSemanticActions();

    virtual ~PythonSemanticActions() override = default;
};
