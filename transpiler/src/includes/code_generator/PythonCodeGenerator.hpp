#pragma once

#include "core/CodeGenerator.hpp"

// Generates Python code from PHP's AST
class PythonCodeGenerator : public CodeGenerator
{

    inline void init();

    virtual void generate_assign(const AST_Node *node) override final;

    inline void generate_condition_friendly_assign(const AST_Node *node);

    virtual void generate_function_def(const AST_Node *node, bool is_method = false) override final;

    virtual void generate_function_params(const AST_Node *params) override final;

    virtual void generate_class_def(const AST_Node *class_def) override final;

    virtual void generate_bin_op(const AST_Node *node) override final;

    virtual void generate_unary_op(const AST_Node *node) override final;

    virtual void generate_if_statement(const AST_Node *node) override final;

    virtual void generate_while_statement(const AST_Node *node) override final;

    virtual void generate_try_catch_finally_statement(const AST_Node *node) override final;

    virtual void generate_object_chain(const AST_Node *node) override final;

    inline void generate_condition(const AST_Node *node);

    // inline void generate_variable_starting_construct(const AST_Node *node);

    // inline void generate_expression_operand(const AST_Node *operand);

    // inline void generate_function_call(const AST_Node *node);

    virtual void generate_return_statement(const AST_Node *node) override final;

    inline void generate_for_loop(const AST_Node *node);

    virtual void generate_foreach_loop(const AST_Node *node) override final;

    inline void generate_echo_statement(const AST_Node *node);

    virtual void generate_var_construct(const AST_Node *node) override final;

    virtual void generate_access_mod(const AST_Node *node) override final;

    virtual void generate_method_def(const AST_Node *node) override final;

    inline bool is_plain_variable(const AST_Node *node);

    virtual bool is_shortcircuting_op(const AST_Node *node) const override final;

    inline bool ends_with_postfix_op(const AST_Node *node);

    const std::unordered_set<DataType> &get_class_member_types(const AST_Node *node);

    inline std::string name_mangle(const std::string &name, AccessSpecifier access_specifier);

    inline void transpile_triple_equal(const AST_Node *node);

    inline void transpile_prefix_op(const AST_Node *op, bool walrus = false);

    inline void transpile_postfix_op(const AST_Node *op, bool in_expr = false, bool stand_alone = false);

    inline bool is_compound_assignment(const std::string &op);

    inline bool is_postfix_op(const AST_Node *node);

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

    virtual void generate_block(const AST_Node *node) override final;

    virtual bool translate_built_in_functions(const AST_Node *node) override final;

    inline void generate_nodes(std::vector<const AST_Node *> &nodes);

    virtual void generate_language_specific_statements(const AST_Node *stmt) override final;

    virtual bool is_this(const AST_Node *node) const override final;

    // size_t indent_level;

    // // 4 spaces
    // const std::string indent;

    bool assign_in_expression;

    std::vector<const AST_Node *> nodes_to_increment_postgen;

    std::vector<const AST_Node *> nodes_to_increment_before_return;

    std::stack<const AST_Node *> nodes_to_increment_block_end;

    bool in_ctor;

    bool in_return;

    bool in_condition;

    // Override to write with indentation
    // void write_with_indent(const std::string &code, bool apply_separator = false);

public:
    PythonCodeGenerator(char separator = '\n');

    PythonCodeGenerator(std::ostream &output, char separator = '\n');

    PythonCodeGenerator(const std::string &output_file, char separator = '\n');
};
