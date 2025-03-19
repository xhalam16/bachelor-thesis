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

class SemanticASTactions : public ISemanticAction<Rule>
{

    AST ast; // AST we will be building

    // Tables we will be filling
    GlobalSymbolTable &global_symbol_table;

    ClassSymbolTable *current_class_symbol_table;

    FunctionSymbolTable *current_function_symbol_table;

    std::deque<AST_Node *> nodes_queue;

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

        NONE
    };

public:
    using Node = AST_Node::NodeType;

protected:
    AST &get_ast();

    const std::deque<AST_Node *> &get_queue() const;

    void set_current_class_symbol_table(ClassSymbolTable *table);

    void set_current_function_symbol_table(FunctionSymbolTable *table);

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

    void print_queue() const;

    template <typename... Children>
    AST_Node *make_tree(const std::string &value, Node type, Children... children);

    void fill_symtable(const std::string &id, SemanticASTactions::IDType id_type, AccessSpecifier specifier = AccessSpecifier::UNUSED);

    virtual std::unordered_set<DataType> types_from_string(const std::string &type_str) const = 0;

public:
    SemanticASTactions(const std::string &root_value);

    virtual bool is_statement_end(const Rule &r) const = 0;

    const AST &get_ast() const;

    virtual ~SemanticASTactions() = default;
};

#include "../templates/SemanticASTactions.tpp"
