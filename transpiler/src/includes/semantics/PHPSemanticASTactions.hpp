#pragma once

#include "core/SemanticASTactions.hpp"
#include "utils/VectorUtils.hpp"

class PHPSemanticASTactions : public SemanticASTactions
{

    inline void expression_operator_expression(const std::string &op, bool is_binary = true);

    inline void pop_identifier();

    inline void postfix_operator(const std::string &op);

    inline void object_property(const std::string &prop_name);

    inline bool is_expression_op_expression(const Rule &r);

    inline bool is_assign_op(const std::string &op);

    inline void append_or_override(const std::string &val, Node type, QDIR dir, bool add_to_q = true);

    inline void append_no_pop(const std::string &val, Node type, QDIR dir, bool add_to_q = true);

    inline void add_class_member(const std::string &val, Node type, bool pop = true, bool add_to_q = false);

    inline void add_class_member(AST_Node *member, bool pop = true, bool add_to_q = false);

    // ------------------ Semantic AST actions ------------------

    inline void ast_STATEMENT_CLASSDEF();

    inline AST_Node *ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(AST_Node **inheritance_node = nullptr);

    inline void ast_IDENTIFIER_identifier(const std::string &id_value);

    inline void ast_INHERITANCE_extends_CLASSNAME();

    inline void ast_EXPRESSION_eq_EXPRESSION();

    inline void ast_EXPRESSION_plus_EXPRESSION();

    inline void ast_LITERAL_literal(const std::string &literal_value, Node literal_type);

    inline void ast_increment_decrement(const std::string &op);

    inline void ast_COMMAND_WHILESTATEMENT();

    inline AST_Node *ast_COMMAND_IFSTATEMENT();

    inline void ast_ELSEIFSTATEMENT(AST_Node *if_node);

    inline void ast_ELSESTATEMENT(AST_Node *if_node);

    inline AST_Node *ast_FUNCTIONDEF();

    inline AST_Node *ast_RETURNSTATEMENT();

    inline void ast_PARAMETER(AST_Node *params);

    inline void ast_ACCESSMODIFIER(const std::string &mod, AST_Node *class_body);

    inline void ast_GLOBAL();

    inline void ast_DATATYPE(const std::string &type_str);

    // State variables
    bool preincrement_decrement;

    bool next_identifier_variable;

    bool next_id_expression;

    bool next_datatype_nullable;

    IDType next_id_type;

    unsigned body_count;

    bool last_body_end_functiondef;

protected:
    virtual std::unordered_set<DataType> types_from_string(const std::string &type_str) const override final;

public:
    PHPSemanticASTactions(const std::string &root_value);

    virtual inline void perform_semantic_action(const Rule &rule) override final;

    virtual inline bool is_statement_end(const Rule &r) const override final;

    virtual ~PHPSemanticASTactions() override = default;
};
