#pragma once
#include "parser/ast/AST.hpp"
#include "semantics/core/AccessSpecifier.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include <ostream>
#include <fstream>
#include <regex>

class CodeGenerator
{
private:
    std::ostream *output_stream; // This is where the write operations are performed

    std::ofstream file_stream; // Stores the file stream if the output is a file

    std::string fname;

    char command_separator;

    ClassSymbolTable *current_class;

protected:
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

    virtual void preamble() = 0;

    virtual void postamble() = 0;

    virtual void generate(const AST_Node *node) = 0;

    virtual void postgenerate_action() = 0;

    virtual std::string translate_operators(const std::string &op, bool short_circuit = true) = 0;

    virtual std::string translate_identifiers(const std::string &name) = 0;

    virtual std::string translate_datatypes(DataType type, bool nullable = false) = 0;

    virtual void transpile_comment(const std::string &comment) = 0;

    virtual void generate_ml_comment(const AST_Node *node) = 0;

    virtual bool translate_built_in_functions(const AST_Node *node) = 0;

    virtual bool is_shortcircuting_op(const AST_Node *node) const = 0;

    std::string generate_type_annotation(const std::unordered_set<DataType> &types);

    void generate_array_literal(const AST_Node *node);

    void generate_function_args(const AST_Node *args);

    void generate_function_call(const AST_Node *node);

    void generate_variable_starting_construct(const AST_Node *node);

    void generate_array_access(const AST_Node *node);

    void generate_comment(const AST_Node *node);

    // Generate functions
    virtual void generate_assign(const AST_Node *node, bool generate_type = false) = 0;

    virtual void generate_function_def(const AST_Node *node, bool is_method = false) = 0;

    virtual void generate_function_params(const AST_Node *params) = 0;

    virtual void generate_class_def(const AST_Node *class_def) = 0;

    virtual void generate_bin_op(const AST_Node *node) = 0;

    virtual void generate_unary_op(const AST_Node *node) = 0;

    virtual void generate_if_statement(const AST_Node *node) = 0;

    virtual void generate_while_statement(const AST_Node *node) = 0;

    virtual void generate_try_catch_finally_statement(const AST_Node *node) = 0;

    virtual void generate_object_chain(const AST_Node *node) = 0;

    virtual void generate_foreach_loop(const AST_Node *node) = 0;

public:
    explicit CodeGenerator(char separator);

    CodeGenerator(std::ostream &output, char separator);

    CodeGenerator(const std::string &output_file, char separator);

    void generate_code(const AST &ast);

    void set_command_separator(char separator);

    virtual ~CodeGenerator();
};
