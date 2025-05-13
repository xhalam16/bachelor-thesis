/**
 * @file SemanticActions.hpp
 * @brief Header file for the SemanticActions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include "parser/ast/AST.hpp"
#include "ISemanticAction.hpp"
#include "semantics/core/DataType.hpp"
#include "semantics/symtable/core/SymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/FunctionSymbolTable.hpp"
#include <stack>
#include "utils/Utility.hpp"
#include "exceptions/Exceptions.hpp"

/**
 * @class SemanticActions
 *
 * @brief Class for performing semantic actions on the AST
 *
 * @implements ISemanticAction
 */
class SemanticActions : public ISemanticAction<const AST_Node *>
{
    GlobalSymbolTable &global_symbol_table;

    SymbolTable *current_symbol_table;

    ClassSymbolTable *backup_class_table;

    bool contains_return(const AST_Node *node) const;

protected:
    virtual bool is_loop(const AST_Node *node) const abstract;

    virtual bool is_loop_block(const AST_Node *node) const;

    virtual bool is_division_op(const std::string &op) const abstract;

    virtual void language_specific_function_call_check(const AST_Node *call) const abstract;

    virtual void language_specific_unary_op_handler(const AST_Node *unary_op) abstract;

    virtual void language_specific_statement_handler(const AST_Node *statement) abstract;

    bool division_by_zero(const AST_Node *node) const;

    bool is_inside_loop(const AST_Node *node) const;

    bool is_return(const AST_Node *node) const;

    bool is_if_statement(const AST_Node *node) const;

    bool is_else_statement(const AST_Node *node) const;

    bool is_try_statement(const AST_Node *node) const;

    bool is_finally_statement(const AST_Node *node) const;

    virtual bool is_void_return_type(const AST_Node *return_type) const abstract;

    virtual void add_builtin_features() abstract;

    using DType = DataType::DataTypeEnum;

    GlobalSymbolTable &global_table();

    SymbolTable *current_table();

    ClassSymbolTable *backup_table();

    // const versions of the above (so it can be called from const methods)
    const GlobalSymbolTable &global_table() const;

    const SymbolTable *current_table() const;

    const ClassSymbolTable *backup_table() const;

    void set_current_table(SymbolTable *symbol_table);

    void set_backup_table(ClassSymbolTable *symbol_table);

    bool is_variable(const AST_Node *expression) const;

    // This theoretically could be non-abstract, because it's the same for all languages
    bool is_array_element(const AST_Node *expression) const;

    bool is_assignable(const AST_Node *expression);

    bool variables_exist(const AST_Node *expression_rhs);

    using Node = AST_Node::NodeType;

    bool is_static_typed(const AST_Node *leftside) const;

    void semantic_assign(const AST_Node *expression);

    void semantic_function_def(const AST_Node *definition);

    virtual void semantic_method_def(const AST_Node *definition) abstract;

    void semantic_function_call(const AST_Node *call, FunctionSymbolTable *existing_function_table = nullptr);

    void semantic_function_argument(const AST_Node *arg, const FunctionSymbolData::FunctionParameter &param, const FunctionSymbolTable *func_table);

    std::unordered_set<DataType> validate_object_chain(const AST_Node *object_chain, ClassSymbolTable **last_class_table = nullptr);

    std::unordered_set<DataType> validate_array_access(const AST_Node *array_access, const SymbolTable *lookin = nullptr);

    void validate_function_call_args(const AST_Node *call, const FunctionSymbolData *func_data, const FunctionSymbolTable *func_table);

    // Note: virtual but NOT abstract
    virtual size_t get_method_args_offset();

    void semantic_try_catch_finally(const AST_Node *try_catch_finally);

    bool semantic_condition(const AST_Node *condition);

    void semantic_if_statement(const AST_Node *if_stmt);

    virtual void semantic_for_loop(const AST_Node *for_loop) abstract;

    void semantic_return(const AST_Node *return_stmt);

    void perform_global_statement(const AST_Node *var);

    void semantic_global(const AST_Node *global_stmt);

    void semantic_class_def(const AST_Node *class_def);

    void semantic_throw(const AST_Node *throw_stmt);

    virtual bool is_this(const AST_Node *expression) const abstract;

    virtual bool is_operator_new(const std::string &op) const abstract;

    virtual bool is_pure_assign_op(const std::string &op) const abstract;

    virtual bool is_assign_op(const std::string &op) const abstract;

    virtual bool is_relational_op(const std::string &op) const abstract;

    virtual bool is_logical_op(const std::string &op) const abstract;

    virtual bool is_arithmetic_op(const std::string &op) const abstract;

    // For binary operators
    virtual DType determine_type(const DataType &left, const DataType &right, const std::string &op, bool strict_assign = false) const abstract;

    // For unary operators
    virtual DType determine_type(const DataType &operand, const std::string &op) const abstract;

    bool are_compatible(const DataType &left, const DataType &right, const std::string &op) const;

    bool is_compatible(const DataType &operand, const std::string &op) const;

    bool value_is_float(const std::string &value) const;

    bool has_previous_sibling_of_lhs(const AST_Node *expression);

    std::unordered_set<DataType> determine_compatible_set(const std::unordered_set<DataType> &left, const std::unordered_set<DataType> &right, const std::string &op, bool strict_assign = false) const;

    std::unordered_set<DataType> determine_compatible_set(const std::unordered_set<DataType> &operand, const std::string &op) const;

    std::unordered_set<DataType> determine_array_types(const AST_Node *array, bool is_dict = false);

    std::unordered_set<DataType> infer_type(const AST_Node *expression);

    void ensure_return_all_paths(const AST_Node *functionDef) const;

    void ensure_only_in_function();

    virtual std::string get_ctor_name() const abstract;

    virtual void perform_function_call_transformation(const AST_Node *call, const FunctionSymbolTable *func_table) abstract;

public:
    static bool is_object_property(const AST_Node *expression);

    SemanticActions();

    virtual void perform_semantic_action(const AST_Node *const &determinant) override final;

    virtual ~SemanticActions() = default;
};
