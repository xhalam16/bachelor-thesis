/**
 * @file CodeGenerator.hpp
 * @brief Header file for the CodeGenerator class
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#pragma once
#include "parser/ast/AST.hpp"
#include "semantics/core/AccessSpecifier.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include <ostream>
#include <fstream>
#include <regex>
#include "utils/Utility.hpp"

/**
 * @class CodeGenerator
 * @brief Abstract class representing a code generator
 *
 * @details The class represents a code generator that generates code in target language from an AST of source language (Abstract Syntax Tree).
 * @note This class is abstract
 */
class CodeGenerator
{
private:
    /**
     * @brief The output stream to which the generated code is written
     * @note Universal stream regardless of the output type (stdout or file)
     */
    std::ostream *output_stream;

    /**
     * @brief The output file stream to which the generated code is written
     * @note Not used if writing into stdout
     */
    std::ofstream file_stream;

    /**
     * @brief The name of the output file
     * @note Used only if writing into file
     */
    std::string fname;

    /**
     * @brief The character used to separate commands in the generated code
     */
    char command_separator;

    /**
     * @brief The current class symbol table
     * @note Used as contextual clue for the generator
     */
    ClassSymbolTable *current_class;

    /**
     * @brief The current indentation level
     * @note Used for pretty printing the generated code, or in some languages for
     * mandatory indentation
     */
    size_t indent_level;

    /**
     * @brief The string used for indentation
     * @note Assuming 4 spaces
     */
    const std::string indent;

protected:
    /**
     * @brief Typedef alias for the AST node type
     * @typedef Node
     */
    using Node = AST_Node::NodeType;

    /**
     * @brief Ensures that the command separator is present after the given node
     * @param node The AST node to analyze
     */
    void ensure_separator(const AST_Node *node);

    /**
     * @brief Gets the current indentation level as a string
     * @return The current indentation level as a string
     */
    std::string get_current_indent();

    /**
     * @brief Increments the indentation level
     */
    void increment_indent();

    /**
     * @brief Decrements the indentation level
     */
    void decrement_indent();

    /**
     * @brief Writes into the output stream with preceding indentation
     * @param code The code to write
     * @param apply_separator Whether to apply the command separator after the code
     */
    void write_with_indent(const std::string &code, bool apply_separator = false);

    /**
     * @brief Writes the current indentation to the output stream
     */
    void write_current_indent();

    /**
     * @brief Returns the current class symbol table
     * @return The current class symbol table
     * @note Used as contextual clue for the generator
     */
    ClassSymbolTable *get_current_class() const;

    /**
     * @brief Sets the current class symbol table
     * @param class_symbol_table The class symbol table to set
     */
    void set_current_class(ClassSymbolTable *class_symbol_table);

    /**
     * @brief Resets the current class symbol table
     * @note Used to reset the class context after leaving a class scope
     */
    void reset_current_class();

    /**
     * @brief Checks if the current class symbol table is set
     * @return True if the current class symbol table is set, false otherwise
     */
    bool in_class() const;

    /**
     * @brief Writes the given code to the output stream
     * @param code The code to write
     * @param apply_separator Whether to apply the command separator after the code
     */
    void write(const std::string &code, bool apply_separator = false);

    /**
     * @brief Writes provided code to the output stream with a new line
     * @param code The code to write
     * @param apply_separator Whether to apply the command separator after the code
     */
    void writeLn(const std::string &code, bool apply_separator = false);

    /**
     * @brief Writes a new line to the output stream
     */
    void writeLn();

    /**
     * @brief Writes the command separator to the output stream
     */
    void writeSeparator();

    /**
     * @brief Clears the output stream
     */
    void clear();

    /**
     * @brief Flushes the output stream
     */
    void flush();

    /**
     * @brief Writes the preamble (header) of the generated code
     * @note virtual abstract
     */
    virtual void preamble() abstract;

    /**
     * @brief Writes the postamble (footer) of the generated code
     * @note virtual abstract
     */
    virtual void postamble() abstract;

    /**
     * @brief Writes the action to be performed after generating a node
     * @note virtual abstract
     */
    virtual void postgenerate_action() abstract;

    /**
     * @brief Does the given node represent a `this` keyword?
     * @param node The AST node to check
     * @return Boolean indicating whether the node represents a `this` keyword
     * @note virtual abstract
     */
    virtual bool is_this(const AST_Node *node) const abstract;

    /**
     * @brief Checks if the given node is a short-circuiting operator
     * @param node The AST node to check
     * @return Boolean indicating whether the node is a short-circuiting operator
     * @note virtual abstract
     */
    virtual bool is_shortcircuting_op(const AST_Node *node) const abstract;

    /********** TRANSLATE FUNCTIONS **********/
    /**
     * @brief Translation function for operators
     * @param op The operator to translate
     * @param short_circuit Whether to use short-circuiting operators
     * @return The translated operator
     *
     * @note virtual abstract
     */
    virtual std::string translate_operators(const std::string &op, bool short_circuit = true) abstract;

    /**
     * @brief Translation function for identifiers
     * @param name The identifier to translate
     * @return The translated identifier
     *
     * @note virtual abstract
     */
    virtual std::string translate_identifiers(const std::string &name) abstract;

    /**
     * @brief Translation function for data types
     * @param type The data type to translate
     * @param nullable Whether the data type can also be null
     * @return The translated data type
     *
     * @note virtual abstract
     */
    virtual std::string translate_datatypes(const DataType &type, bool nullable = false) abstract;

    /**
     * @brief Translation function for literals
     * @param literal The literal to translate
     * @return The translated literal
     *
     * @note virtual abstract
     */
    virtual std::string translate_literals(const std::string &literal) abstract;

    /**
     * @brief Translation function for keywords
     * @param keyword The keyword to translate
     * @return The translated keyword
     *
     * @note virtual abstract
     */
    virtual std::string translate_keywords(const std::string &keyword) abstract;

    /**
     * @brief Translation function for built-in features
     * @param node The built-in feature to translate
     * @return Truthy value incidcating if the function found equvalent in the target language
     *
     * @note virtual abstract
     */
    virtual bool translate_built_in_functions(const AST_Node *node) abstract;

    /********** GENERATE and TRANSPILATION FUNCTIONS **********/

    /**
     * @brief Transpiles a comment to the target language
     * @param comment The comment to transpile
     * @note virtual abstract
     */
    virtual void transpile_comment(const std::string &comment) abstract;

    /**
     * @brief Generates a multi-line comment in the target language based on the given comment AST node
     * @param node The AST node representing the comment
     * @note virtual abstract
     */
    virtual void generate_ml_comment(const AST_Node *node) abstract;

    /**
     * @brief Generates a comment in the target language based on the given comment AST node
     * @param node The AST node representing the comment
     */
    void generate_comment(const AST_Node *node);

    /**
     * @brief Generates a type annotation for the given data types
     * @param types The data types to generate the annotation for
     * @return The generated type annotation
     */
    std::string generate_type_annotation(const std::unordered_set<DataType> &types);

    /**
     * @brief Generates expression operand
     * @param operand The operand to generate
     */
    void generate_expression_operand(const AST_Node *operand);

    /**
     * @brief Generates an array literal in the target language
     * @param node The AST node representing the array literal
     */
    void generate_array_literal(const AST_Node *node);

    /**
     * @brief Generates a dictionary literal in the target language
     * @param node The AST node representing the dictionary literal
     */
    void generate_dict_literal(const AST_Node *node);

    /**
     * @brief Generates function arguments
     * @param args The AST node representing the function arguments
     */
    void generate_function_args(const AST_Node *args);

    /**
     * @brief Generates a function call in the target language
     * @param node The AST node representing the function call
     */
    void generate_function_call(const AST_Node *node);

    /**
     * @brief Generates a variable starting construct in the target language
     * @param node The AST node representing the variable starting construct
     * @note object chaining, array access, plain variable ...
     */
    void generate_variable_starting_construct(const AST_Node *node);

    /**
     * @brief Generates an array access expression in the target language
     * @param node The AST node representing the array access expression
     *
     */
    void generate_array_access(const AST_Node *node);

    /**
     * @brief Generates a method definition in the target language
     * @param node The AST node representing the method definition
     *
     * @note virtual
     */
    virtual void generate_method_def(const AST_Node *node);

    /**
     * @brief Generates a return statement in the target language
     * @param node The AST node representing the return statement
     *
     * @note virtual
     */
    virtual void generate_return_statement(const AST_Node *node);

    /**
     * @brief Generates a throw exception statement in the target language
     * @param node The AST node representing the throw statement
     */
    void generate_throw_statement(const AST_Node *node);

    /**
     * @brief Generates a function call but performs some additional logical checks
     * @param call The AST node representing the function call
     *
     * @note Calls the generate_function_call function
     * @note Checks for constructors and built-in functions
     */
    void generate_func_call(const AST_Node *call);

    /**
     * @brief Generates a generic statement in the target language
     * @param stmt The AST node representing the statement
     */
    void generate_statement(const AST_Node *stmt);

    /**
     * @brief Generates a `global` statement in the target language
     * @param global_stmt The AST node representing the global statement
     */
    void generate_global_stmt(const AST_Node *global_stmt);

    /**
     * @brief Generates an assignment in the target language
     * @param node The assignment AST node
     * @note Language specific
     *
     * @note virtual abstract
     */
    virtual void generate_assign(const AST_Node *node) abstract;

    /**
     * @brief Generates a function definition in specific target language
     * @param node The AST node representing the function definition
     * @param is_method Whether the function is a method of a class
     * @note virtual abstract
     */
    virtual void generate_function_def(const AST_Node *node, bool is_method = false) abstract;

    /**
     * @brief Generates a function parameters in specific target language
     * @param params The AST node representing the function parameters
     * @note virtual abstract
     */
    virtual void generate_function_params(const AST_Node *params) abstract;

    /**
     * @brief Generates a class definition in specific target language
     * @param class_def The AST node representing the class definition
     * @note virtual abstract
     */
    virtual void generate_class_def(const AST_Node *class_def) abstract;

    /**
     * @brief Generates binary operator in target language
     * @param node The AST node representing the binary operator
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_bin_op(const AST_Node *node) abstract;

    /**
     * @brief Generates unary operator in target language
     * @param node The AST node representing the unary operator
     *
     * @note Language specific
     * @note virtual abstract
     */

    virtual void generate_unary_op(const AST_Node *node) abstract;

    /**
     * @brief Generates an if statement in target language
     * @param node The AST node representing the if statement
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_if_statement(const AST_Node *node) abstract;

    /**
     * @brief Generates a while statement in target language
     * @param node The AST node representing the while statement
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_while_statement(const AST_Node *node) abstract;

    /**
     * @brief Generates try-catch-finally statement in target language
     * @param node The AST node representing the try-catch-finally statement
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_try_catch_finally_statement(const AST_Node *node) abstract;

    /**
     * @brief Generates object chain expression in target language
     * @param node The AST node representing the object chain expression
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_object_chain(const AST_Node *node) abstract;

    /**
     * @brief Generates a foreach loop in target language
     * @param node The AST node representing the foreach loop
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_foreach_loop(const AST_Node *node) abstract;

    /**
     * @brief Generates access modifier representation in target language
     *
     * @param node The AST node representing the access modifier
     *
     * @note Language specific
     * @note virtual abstract
     *
     */
    virtual void generate_access_mod(const AST_Node *node) abstract;

    /**
     * @brief Generates a block of code in target language
     * @param node The AST node representing the block of code
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_block(const AST_Node *node) abstract;

    /**
     * @brief Generates language specific statements
     * @param stmt The AST node of that statement
     * @note Language specific
     * @note virtual abstract
     */

    virtual void generate_language_specific_statements(const AST_Node *stmt) abstract;

    /**
     * @brief Generates a variable starting construct in target language
     * @param node The AST node representing the variable starting construct
     *
     * @note Language specific
     * @note virtual abstract
     */
    virtual void generate_var_construct(const AST_Node *node) abstract;

    /**
     * @brief Main generate function
     *
     * @note Calls the appropriate generate functions based on the AST node type
     *
     */
    void generate(const AST_Node *node);

public:
    /**
     * @brief Constructor for the CodeGenerator class
     * @param separator The character used to separate commands in the generated code
     * @param indent The string used for indentation (default is 4 spaces)
     */
    CodeGenerator(char separator, const std::string &indent = std::string(4, ' '));

    /**
     * @brief Constructor for the CodeGenerator class
     * @param output The output stream to which the generated code is written
     * @param separator The character used as separator between commands
     * @param indent The string used for indentation (default is 4 spaces)
     */
    CodeGenerator(std::ostream &output, char separator, const std::string &indent = std::string(4, ' '));

    /**
     * @brief Constructor for the CodeGenerator class
     * @param output_file The name of the output file to which the generated code is written
     * @param separator The character used as separator between commands
     * @param indent The string used for indentation (default is 4 spaces)
     */
    CodeGenerator(const std::string &output_file, char separator, const std::string &indent = std::string(4, ' '));

    /**
     * @brief Main exported function for generating code
     * @note Traverses the AST and generates code for each node
     * @param ast The AST to generate code for
     *
     */
    void generate_code(const AST &ast);

    /**
     * @brief Dynamically sets the output stream
     *
     * @param separator The new separator
     */
    void set_command_separator(char separator);

    /**
     * @brief Destructor for the CodeGenerator class
     *
     * @note Virtual
     */
    virtual ~CodeGenerator() noexcept;
};

// ************** END OF CLASS CodeGenerator **************//
