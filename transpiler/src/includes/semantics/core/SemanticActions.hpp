#pragma once
#include "parser/ast/AST.hpp"
#include "ISemanticAction.hpp"
#include "semantics/core/DataType.hpp"
#include "semantics/symtable/core/SymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/FunctionSymbolTable.hpp"
#include <stack>

class SemanticActions : public ISemanticAction<const AST_Node *>
{
    GlobalSymbolTable &global_symbol_table;

    SymbolTable *current_symbol_table;

    ClassSymbolTable *backup_class_table;

    bool contains_return(const AST_Node *node) const;

protected:
    virtual bool is_loop(const AST_Node *node) const = 0;

    virtual bool is_loop_block(const AST_Node *node) const = 0;

    bool is_inside_loop(const AST_Node *node) const;

    virtual bool is_return(const AST_Node *node) const = 0;

    virtual bool is_if_statement(const AST_Node *node) const = 0;

    virtual bool is_else_statement(const AST_Node *node) const = 0;

    virtual bool is_void_return_type(const AST_Node *return_type) const = 0;

    virtual void add_builtin_features() = 0;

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

    virtual bool is_variable(const AST_Node *expression) const = 0;

    virtual bool is_object_property(const AST_Node *expression) const = 0;

    // This theoretically could be non-abstract, because it's the same for all languages
    virtual bool is_array_element(const AST_Node *expression) = 0;

    bool is_assignable(const AST_Node *expression);

    bool variables_exist(const AST_Node *expression_rhs);

    using Node = AST_Node::NodeType;

    virtual void semantic_assign(const AST_Node *expression) = 0;

    virtual void semantic_function_def(const AST_Node *definition) = 0;

    virtual void semantic_method_def(const AST_Node *definition) = 0;

    virtual void semantic_function_call(const AST_Node *call, FunctionSymbolTable *existing_function_table = nullptr) = 0;

    virtual void semantic_try_catch_finally(const AST_Node *try_catch_finally) = 0;

    virtual void semantic_if_statement(const AST_Node *if_stmt) = 0;

    virtual void semantic_for_loop(const AST_Node *for_loop) = 0;

    virtual void semantic_foreach_loop(const AST_Node *foreach_loop) = 0;

    virtual bool is_this(const AST_Node *expression) const = 0;

    virtual std::unordered_set<DataType> validate_object_chain(const AST_Node *object_chain) = 0;

    virtual std::unordered_set<DataType> validate_array_access(const AST_Node *array_access) = 0;

    // For binary operators
    virtual DType determine_type(DataType left, DataType right, const std::string &op, bool strict_assign = false) const = 0;

    // For unary operators
    virtual DType determine_type(DataType operand, const std::string &op) const = 0;

    bool are_compatible(const DataType &left, const DataType &right, const std::string &op) const;

    bool is_compatible(const DataType &operand, const std::string &op) const;

    bool value_is_float(const std::string &value) const;

    std::unordered_set<DataType> determine_compatible_set(const std::unordered_set<DataType> &left, const std::unordered_set<DataType> &right, const std::string &op, bool strict_assign = false) const;

    std::unordered_set<DataType> determine_compatible_set(const std::unordered_set<DataType> &operand, const std::string &op) const;

    std::unordered_set<DataType> determine_array_types(const AST_Node *array, bool is_dict = false);

    std::unordered_set<DataType> infer_type(const AST_Node *expression);

    void ensure_return_all_paths(const AST_Node *functionDef) const;

public:
    SemanticActions();

    virtual ~SemanticActions() = default;
};
