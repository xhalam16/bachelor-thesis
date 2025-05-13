
/**
 * @file PythonSemanticASTactions.hpp
 * @brief Header file for the PythonSemanticASTactions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once

#include "core/SemanticASTactions.hpp"
#include "utils/VectorUtils.hpp"

/**
 * @class PythonSemanticASTactions
 *
 * @extends SemanticASTactions
 *
 *
 * @brief Class for performing AST building during semantic analysis for Python
 */
class PythonSemanticASTactions : public SemanticASTactions
{

    bool next_string_dtype;

    inline void ast_PARAMETER(AST_Node **param_type, AST_Node *params);

    inline void ast_REGULAR_ASSIGN(AST_Node **assign_node);

protected:
    virtual std::unordered_set<DataType> types_from_string(const std::string &type_str) const override final;

    virtual void ast_handle_param(AST_Node *param) override final;

    virtual bool is_assign_op(const std::string &op) const override final;

    virtual bool is_ctor_name(const std::string &name) const override final;

    virtual Language lang() const override final;

public:
    PythonSemanticASTactions(const std::string &root_value);

    virtual inline void perform_semantic_action(const Rule &rule) override final;

    virtual inline bool is_statement_end(const Rule &r) const override final;

    virtual ~PythonSemanticASTactions() override = default;
};
