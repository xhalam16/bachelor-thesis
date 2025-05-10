#pragma once
#include "parser/ast/AST.hpp"
#include "semantics/core/AccessSpecifier.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include <ostream>
#include <fstream>
#include <regex>
#include "utils/Utility.hpp"

class CodeGenerator
{
private:
    std::ostream *output_stream; // This is where the write operations are performed

    std::ofstream file_stream; // Stores the file stream if the output is a file

    std::string fname;

    char command_separator;

    ClassSymbolTable *current_class;

    size_t indent_level;

    // 4 spaces
    const std::string indent;

protected:
    void ensure_separator(const AST_Node *node);
    std::string get_current_indent();

    void increment_indent();
    void decrement_indent();

    void write_with_indent(const std::string &code, bool apply_separator = false);

    void write_current_indent();

    ClassSymbolTable *get_current_class() const;

    void set_current_class(ClassSymbolTable *class_symbol_table);

    void reset_current_class();

    bool in_class() const;

    using Node = AST_Node::NodeType;

    void write(const std::string &code, bool apply_separator = false);

    void writeLn(const std::string &code, bool apply_separator = false);

    void writeLn();

    void writeSeparator();

    void clear();

    void flush();

    void generate_expression_operand(const AST_Node *operand);

    virtual void preamble() abstract;

    virtual void postamble() abstract;

    virtual void postgenerate_action() abstract;

    virtual std::string translate_operators(const std::string &op, bool short_circuit = true) abstract;

    virtual std::string translate_identifiers(const std::string &name) abstract;

    virtual std::string translate_datatypes(const DataType &type, bool nullable = false) abstract;

    virtual std::string translate_literals(const std::string &literal) abstract;

    virtual std::string translate_keywords(const std::string &keyword) abstract;

    virtual void transpile_comment(const std::string &comment) abstract;

    virtual void generate_ml_comment(const AST_Node *node) abstract;

    virtual bool translate_built_in_functions(const AST_Node *node) abstract;

    virtual bool is_shortcircuting_op(const AST_Node *node) const abstract;

    std::string generate_type_annotation(const std::unordered_set<DataType> &types);

    void generate_array_literal(const AST_Node *node);

    void generate_dict_literal(const AST_Node *node);

    void generate_function_args(const AST_Node *args);

    void generate_function_call(const AST_Node *node);

    void generate_variable_starting_construct(const AST_Node *node);

    void generate_array_access(const AST_Node *node);

    void generate_comment(const AST_Node *node);

    // Generate functions
    virtual void generate_method_def(const AST_Node *node);

    virtual void generate_return_statement(const AST_Node *node);

    void generate_throw_statement(const AST_Node *node);

    void generate_func_call(const AST_Node *call);

    void generate_statement(const AST_Node *stmt);

    void generate_global_stmt(const AST_Node *global_stmt);

    virtual void generate_assign(const AST_Node *node) abstract;

    virtual void generate_function_def(const AST_Node *node, bool is_method = false) abstract;

    virtual void generate_function_params(const AST_Node *params) abstract;

    virtual void generate_class_def(const AST_Node *class_def) abstract;

    virtual void generate_bin_op(const AST_Node *node) abstract;

    virtual void generate_unary_op(const AST_Node *node) abstract;

    virtual void generate_if_statement(const AST_Node *node) abstract;

    virtual void generate_while_statement(const AST_Node *node) abstract;

    virtual void generate_try_catch_finally_statement(const AST_Node *node) abstract;

    virtual void generate_object_chain(const AST_Node *node) abstract;

    virtual void generate_foreach_loop(const AST_Node *node) abstract;

    virtual void generate_access_mod(const AST_Node *node) abstract;

    virtual void generate_block(const AST_Node *node) abstract;

    virtual void generate_language_specific_statements(const AST_Node *stmt) abstract;

    void generate(const AST_Node *node);

    virtual void generate_var_construct(const AST_Node *node) abstract;

    virtual bool is_this(const AST_Node *node) const abstract;

public:
    CodeGenerator(char separator, const std::string &indent = std::string(4, ' '));

    CodeGenerator(std::ostream &output, char separator, const std::string &indent = std::string(4, ' '));

    CodeGenerator(const std::string &output_file, char separator, const std::string &indent = std::string(4, ' '));

    void generate_code(const AST &ast);

    void set_command_separator(char separator);

    virtual ~CodeGenerator();
};
