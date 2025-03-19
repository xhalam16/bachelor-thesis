#pragma once

#include "core/CodeGenerator.hpp"
#include "semantics/core/AccessSpecifier.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"

// Generates Python code from PHP's AST
class PythonCodeGenerator : public CodeGenerator
{

    inline void init();

    inline void preambule();

    inline void generate_assign(const AST_Node *node, bool generate_type = false);

    inline void generate_condition_friendly_assign(const AST_Node *node);

    inline void generate_function_def(const AST_Node *node, bool is_method = false);

    inline void generate_function_params(const AST_Node *params);

    inline void generate_if_statement(const AST_Node *node);

    inline void generate_while_statement(const AST_Node *node);

    inline void generate_condition(const AST_Node *node);

    inline void generate_variable_starting_construct(const AST_Node *node);

    inline void generate_class_def(const AST_Node *class_def);

    inline void generate_expression_operand(const AST_Node *operand);

    inline void generate_function_call(const AST_Node *node);

    inline void generate_return_statement(const AST_Node *node);

    inline void generate_try_catch_finally_statement(const AST_Node *node);

    inline void generate_array_access(const AST_Node *node);

    inline void generate_object_chain(const AST_Node *node);

    inline void generate_for_loop(const AST_Node *node);

    inline void generate_foreach_loop(const AST_Node *node);

    inline void generate_echo_statement(const AST_Node *node);

    inline bool is_plain_variable(const AST_Node *node);

    inline bool is_shortcircuting_op(const AST_Node *node);

    inline bool ends_with_postfix_op(const AST_Node *node);

    inline std::string translate_operators(const std::string &op, bool short_circuit = true);

    inline std::string translate_identifiers(const std::string &id);

    inline std::string translate_datatypes(DataType type, bool nullable = false);

    inline bool translate_built_in_functions(const AST_Node *node);

    inline std::string generate_type_annotation(const std::unordered_set<DataType> &types);

    const std::unordered_set<DataType> &get_class_member_types(const AST_Node *node);

    inline std::string name_mangle(const std::string &name, AccessSpecifier access_specifier);

    inline void transpile_triple_equal(const AST_Node *node);

    inline void transpile_prefix_op(const AST_Node *op, bool walrus = false);

    inline void transpile_postfix_op(const AST_Node *op, bool in_condition = false, bool stand_alone = false);

    inline bool is_compound_assignment(const std::string &op);

    inline bool is_postfix_op(const AST_Node *node);

    inline void generate(const AST_Node *node);

    inline void generate_nodes(std::vector<const AST_Node *> &nodes);

    size_t indent_level;

    // 4 spaces
    const std::string indent;

    bool assign_in_expression;

    std::vector<const AST_Node *> nodes_to_increment_start;

    std::vector<const AST_Node *> nodes_to_increment_before;

    std::vector<const AST_Node *> nodes_to_increment_end;

    ClassSymbolTable *current_class;

    bool in_ctor;

    bool in_return;

    std::string
    get_current_indent();

    // Override to write with indentation
    void write_with_indent(const std::string &code, bool apply_separator = false);

public:
    PythonCodeGenerator(char separator = ';');

    PythonCodeGenerator(std::ostream &output, char separator = ';');

    PythonCodeGenerator(const std::string &output_file, char separator = ';');

    virtual void generate_code(const AST &php_ast) override;
};
