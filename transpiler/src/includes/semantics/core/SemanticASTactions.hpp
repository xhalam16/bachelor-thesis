/**
 * @file SemanticASTactions.hpp
 * @brief Header file for the SemanticASTactions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once

#include "parser/ast/AST.hpp"
#include "ISemanticAction.hpp"
#include "semantics/symtable/core/SymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/FunctionSymbolTable.hpp"
#include "parser/grammar/Rule.hpp"
#include <deque>
#include <stack>
#include "utils/Utility.hpp"

/**
 * @class SemanticASTactions
 *
 * @brief Class for performing AST action (building) during semantic analysis
 *
 * @implements ISemanticAction
 */
class SemanticASTactions : public ISemanticAction<Rule>
{

protected:
    enum class QDIR
    {
        FRONT,
        BACK
    };

    enum class IDType
    {
        FUNC_NAME,
        FUNC_CALL,
        METHOD_NAME,
        CLASS_NAME,
        INHERITANCE,
        PARAMETER,
        CLASS_VARIABLE,
        ASSIGNABLE_OPERAND,
        GLOBAL,
        OBJECT_PROPERTY,
        DATATYPE,
        CATCH_PARAM,
        FOEACH_ARRAY,
        FOREACH_VARIABLE,
        FOREACH_KEY,
        FOREACH_KEY_TO_VAL,
        FUNC_BODY,
        RESET_FOREACH_ARRAY,

        NONE
    };

private:
    AST ast; // AST we will be building

    // Tables we will be filling
    GlobalSymbolTable &global_symbol_table;

    ClassSymbolTable *current_class_symbol_table;

    FunctionSymbolTable *current_function_symbol_table;

    std::deque<AST_Node *> nodes_queue;

    IDType next_id_type;

    bool next_identifier_variable;

    bool next_id_expression;

    bool next_datatype_nullable;

    bool last_body_end_functiondef;

    bool last_this;

    unsigned body_count;

    static inline const std::string OPTIONAL_DATA_TYPE = "?";

    inline SymbolTable *current_non_class_table();

    inline SymbolTable *current_non_function_table();

public:
    using Node = AST_Node::NodeType;

protected:
    // ------------------ Getters and setters ------------------
    void set_currently_used_access_specifier(AccessSpecifier specifier);

    AST &get_ast();

    const std::deque<AST_Node *> &get_queue() const;

    void set_current_class_symbol_table(ClassSymbolTable *table);

    void set_current_function_symbol_table(FunctionSymbolTable *table);

    void set_next_id_type(IDType type);

    IDType get_next_id_type() const;

    void set_next_identifier_variable(bool value);

    bool get_next_identifier_variable() const;

    void set_next_id_expression(bool value);

    bool get_next_id_expression() const;

    void set_next_datatype_nullable(bool value);

    bool get_next_datatype_nullable() const;

    void set_last_body_end_functiondef(bool value);

    bool get_last_body_end_functiondef() const;

    unsigned get_body_count() const;

    void increment_body_count();

    void decrement_body_count();

    // ------------------ Queue operations ------------------

    void add_to_queue(AST_Node *node);

    void add_n_to_queue(const std::vector<AST_Node *> &nodes);

    AST_Node *get_from_queue(QDIR dir, bool pop = true);

    AST_Node *get_queue_front(bool pop = true);

    AST_Node *get_queue_back(bool pop = true);

    void pop(SemanticASTactions::QDIR dir = SemanticASTactions::QDIR::FRONT);

    void change_value(const std::string &new_value, Node node_type, QDIR dir, bool pop = true);

    void change_value_front(const std::string &new_value, Node node_type, bool pop = true);

    void change_value_back(const std::string &new_value, Node node_type, bool pop = true);

    void add_tree_node(AST_Node *node, SemanticASTactions::QDIR dir = SemanticASTactions::QDIR::FRONT, bool pop_when_not_block = true);

    void add_class_member(const std::string &val, Node type, bool pop = true, bool add_to_q = false);

    void add_class_member(AST_Node *member, bool pop = true, bool add_to_q = false);

    void append_or_override(const std::string &val, Node type, QDIR dir, bool add_to_q = true);

    void append(AST_Node *node, QDIR dir, bool pop = false, bool add_to_q = false);

    void print_queue() const;

    template <typename... Children>
    AST_Node *make_tree(const std::string &value, Node type, Children... children);

    void fill_symtable(const std::string &id, SemanticASTactions::IDType id_type, AccessSpecifier specifier = AccessSpecifier::UNUSED);

    void fill_function_param(const std::string &id, const std::string &type, const std::string &function_name);

    virtual std::unordered_set<DataType> types_from_string(const std::string &type_str) const abstract;

    virtual bool is_ctor_name(const std::string &name) const abstract;

    // AST actions

    bool is_expression_op_expression(const Rule &r);

    bool is_op_expression(const Rule &r);

    void ast_LITERAL_literal(const std::string &literal_value, Node literal_type);

    void expression_operator_expression(const std::string &op, bool is_binary = true);

    virtual bool is_assign_op(const std::string &op) const abstract;

    virtual Language lang() const abstract;

    virtual void ast_handle_param(AST_Node *param) abstract;

    void ast_object_property(const std::string &prop_name);

    void ast_DATATYPE(const std::string &type_str);

    AST_Node *ast_RETURNSTATEMENT();

    AST_Node *ast_FUNCTIONDEF();

    void ast_IDENTIFIER_identifier(const std::string &id_value);

    void ast_STATEMENT_CLASSDEF();

    AST_Node *ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(AST_Node **inheritance_node = nullptr);

    void ast_INHERITANCE_extends_CLASSNAME();

    void ast_ACCESSMODIFIER(const std::string &mod, AST_Node *class_body);

    void ast_COMMAND_WHILESTATEMENT();

    AST_Node *ast_COMMAND_IFSTATEMENT();

    void ast_ELSEIFSTATEMENT(AST_Node *if_node);

    void ast_ELSESTATEMENT(AST_Node *if_node);

    void ast_GLOBAL();

    AST_Node *ast_TRYSTATEMENT();

    void ast_CATCHSTATEMENT(AST_Node *try_node);

    void ast_FINALLYSTATEMENT(AST_Node *try_node);

    void ast_THROWSTATEMENT();

    void ast_COMMAND_FOREACHLOOP(bool incoming_array = true);

    void ast_BREAK_CONTINUE(const std::string &keyword);

    void ast_FUNCTIONCALL();

    void ast_FUNCTION_ARGUMENT();

    void ast_ARRAY_ELEMENT();

    void ast_DICT_ELEMENT();

    void ast_INDEX();

    void ast_OBJECT_PROP_CALL();

public:
    static std::string make_optional_dtype(const std::string &type_str);

    static bool is_optional_dtype(const std::string &type_str);

    SemanticASTactions(const std::string &root_value);

    virtual bool is_statement_end(const Rule &r) const abstract;

    const AST &get_ast() const;

    void append_comment(const Comment &comment);

    virtual ~SemanticASTactions();
};

#include "../templates/SemanticASTactions.tpp"
