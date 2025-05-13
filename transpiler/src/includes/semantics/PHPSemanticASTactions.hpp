
/**
 * @file PHPSemanticASTactions.hpp
 * @brief Header file for the PHPSemanticASTactions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once

#include "core/SemanticASTactions.hpp"
#include "utils/VectorUtils.hpp"

/**
 * @class PHPSemanticASTactions
 *
 * @extends SemanticASTactions
 *
 * @brief Class for performing AST building during semantic analysis in PHP
 */
class PHPSemanticASTactions : public SemanticASTactions
{

    inline void pop_identifier();

    inline void postfix_operator(const std::string &op);

    virtual bool is_assign_op(const std::string &op) const override final;

    // ------------------ Semantic AST actions ------------------

    inline void ast_increment_decrement(const std::string &op);

    inline void ast_COMMAND_FORLOOP();

    inline void ast_ECHO();

    inline void ast_ECHO_arg();

    inline void ast_PARAMETER(AST_Node *params);

    // State variables
    bool preincrement_decrement;

protected:
    virtual std::unordered_set<DataType> types_from_string(const std::string &type_str) const override final;

    virtual void ast_handle_param(AST_Node *param) override final;

    virtual bool is_ctor_name(const std::string &name) const override final;

    virtual Language lang() const override final;

public:
    PHPSemanticASTactions(const std::string &root_value);

    virtual inline void perform_semantic_action(const Rule &rule) override final;

    virtual inline bool is_statement_end(const Rule &r) const override final;

    virtual ~PHPSemanticASTactions() override = default;
};
