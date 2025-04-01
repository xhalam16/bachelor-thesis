#pragma once

#include "core/SemanticASTactions.hpp"
#include "utils/VectorUtils.hpp"

class PHPSemanticASTactions : public SemanticASTactions
{

    // inline void expression_operator_expression(const std::string &op, bool is_binary = true);

    inline void pop_identifier();

    inline void postfix_operator(const std::string &op);

    // inline void object_property(const std::string &prop_name);

    virtual bool is_assign_op(const std::string &op) const override final;

    // ------------------ Semantic AST actions ------------------

    inline void ast_increment_decrement(const std::string &op);

    inline void ast_COMMAND_FORLOOP();

    // inline AST_Node *ast_FUNCTIONDEF();

    // inline AST_Node *ast_RETURNSTATEMENT();

    // inline void ast_PARAMETER(AST_Node *params);

    // inline void ast_GLOBAL();

    // inline void ast_DATATYPE(const std::string &type_str);

    // inline void ast_FUNCTIONCALL();

    // State variables
    bool preincrement_decrement;

    // unsigned body_count;

protected:
    virtual std::unordered_set<DataType> types_from_string(const std::string &type_str) const override final;

    virtual void ast_handle_param(AST_Node *param) override final;

public:
    PHPSemanticASTactions(const std::string &root_value);

    virtual inline void perform_semantic_action(const Rule &rule) override final;

    virtual inline bool is_statement_end(const Rule &r) const override final;

    virtual ~PHPSemanticASTactions() override = default;
};
