#pragma once

#include "core/CodeGenerator.hpp"

class PHPCodeGenerator : public CodeGenerator
{

private:
    bool include_braces;

    void generate_class_variables(std::vector<std::pair<std::string, const SymtableElement *>> class_variables);

    std::string unmangle_name(const std::string &var_name, AccessSpecifier spec);

    void generate_iterable(const AST_Node *node);

    virtual void preamble() override final;

    virtual void postamble() override final;

    virtual void postgenerate_action() override final;

    virtual std::string translate_operators(const std::string &op, bool short_circuit = true) override final;

    virtual std::string translate_identifiers(const std::string &id) override final;

    virtual std::string translate_datatypes(const DataType &type, bool nullable = false) override final;

    virtual std::string translate_literals(const std::string &literal) override final;

    virtual std::string translate_keywords(const std::string &keyword) override final;

    virtual void transpile_comment(const std::string &comment) override final;

    virtual void generate_ml_comment(const AST_Node *node) override final;

    virtual bool translate_built_in_functions(const AST_Node *node) override final;

    virtual bool is_shortcircuting_op(const AST_Node *node) const override final;


    inline void generate_intdiv_compount_assign(const AST_Node *node);

    virtual void generate_assign(const AST_Node *node) override final;

    virtual void generate_function_def(const AST_Node *node, bool is_method = false) override final;

    virtual void generate_function_params(const AST_Node *params) override final;

    virtual void generate_class_def(const AST_Node *class_def) override final;

    virtual void generate_bin_op(const AST_Node *node) override final;

    virtual void generate_unary_op(const AST_Node *node) override final;

    virtual void generate_if_statement(const AST_Node *node) override final;

    virtual void generate_while_statement(const AST_Node *node) override final;

    virtual void generate_try_catch_finally_statement(const AST_Node *node) override final;

    virtual void generate_object_chain(const AST_Node *node) override final;

    virtual void generate_foreach_loop(const AST_Node *node) override final;

    bool check_for_triple_equals(const AST_Node *node, const AST_Node **a, const AST_Node **b);

    virtual void generate_var_construct(const AST_Node *node) override final;

    virtual void generate_access_mod(const AST_Node *node) override final;

    virtual void generate_block(const AST_Node *node) override final;

    virtual void generate_language_specific_statements(const AST_Node *stmt) override final;

    virtual bool is_this(const AST_Node *node) const override final;

public:
    PHPCodeGenerator(char separator = ';');
    PHPCodeGenerator(std::ostream &output, char separator = ';');
    PHPCodeGenerator(const std::string &output_file, char separator = ';');
};
