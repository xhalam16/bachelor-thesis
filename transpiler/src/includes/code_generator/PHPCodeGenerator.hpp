/**
 * @file PHPCodeGenerator.hpp
 * @brief Header file for the PHPCodeGenerator class
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#pragma once

#include "core/CodeGenerator.hpp"

/**
 * @class PHPCodeGenerator
 * @extends CodeGenerator
 *
 * @brief Class representing a code generator for PHP language
 *
 * @details This class generates PHP code from Python AST nodes.
 *
 * @note PHP Code Generator = PHP is expected to be the target language
 */
class PHPCodeGenerator : public CodeGenerator
{

private:
    /**
     * @brief Helper state flag to determine if the braces should be included in generating body
     */
    bool include_braces;

    //************** POLYMORPHIC OVERRIDES **************//

    /**
     * @brief Generates preamble (header) of the generated code
     * @details Generates PHP opening tag and some comments
     *
     * @note virtual, override
     */
    virtual void preamble() override final;

    /**
     * @brief Generates postamble (footer) of the generated code
     * @details Generates PHP closing tag and some comments
     *
     * @note virtual, override
     */
    virtual void postamble() override final;

    /**
     * @brief Provides postgenerate action
     * @details This function does nothing (for now)
     *
     * @note virtual, override
     */
    virtual void postgenerate_action() override final;

    /**
     * @brief Translate operator mapping
     * @details This function translates operators from Python to PHP
     * @param op The operator to be translated
     * @param short_circuit Whether to use short-circuiting operators
     *
     * @return The translated operator
     * @note virtual, override
     *
     */
    virtual std::string translate_operators(const std::string &op, bool short_circuit = true) override final;

    /**
     * @brief Translate identifier mapping
     * @details This function translates identifiers from Python to PHP
     * @param op The identifier to be translated
     *
     * @return The translated identifier
     * @note virtual, override
     *
     */
    virtual std::string translate_identifiers(const std::string &id) override final;

    /**
     * @brief Translate data type mapping
     * @details This function translates data types from Python to PHP
     * @param type The data type to be translated
     * @param nullable Whether the data type can also be null
     *
     * @return The translated data type
     * @note virtual, override
     *
     */
    virtual std::string translate_datatypes(const DataType &type, bool nullable = false) override final;

    /**
     * @brief Translate literal mapping
     * @details This function translates literals from Python to PHP
     * @param literal The literal to be translated
     *
     * @return The translated literal
     * @note virtual, override
     *
     */
    virtual std::string translate_literals(const std::string &literal) override final;

    /**
     * @brief Translate keywords mapping
     * @details This function translates keywords from Python to PHP
     * @param keyword The keyword to be translated
     *
     * @return The translated keyword
     * @note virtual, override
     *
     */
    virtual std::string translate_keywords(const std::string &keyword) override final;

    /**
     * @brief Translate built-in functions mapping
     * @details This function translates built-in functions from Python to PHP
     * @param node The AST node representing the function call
     *
     * @return true if the function was translated, false otherwise
     * @note virtual, override
     *
     */
    virtual bool translate_built_in_functions(const AST_Node *node) override final;

    /**
     * @brief Converts Python comment to PHP comment
     *
     * @param comment The comment to be converted
     *
     * @note virtual, override
     */
    virtual void transpile_comment(const std::string &comment) override final;

    /**
     * @brief Generates PHP multiline comment
     *
     * @param node The AST node representing the comment
     *
     * @note virtual, override
     */
    virtual void generate_ml_comment(const AST_Node *node) override final;

    /**
     * @brief Checks if provided operator (in node) is a short-circuiting operator
     *
     * @param node The AST node representing the operator
     *
     * @note virtual, override
     */
    virtual bool is_shortcircuting_op(const AST_Node *node) const override final;

    /**
     * @brief Generates PHP's assign statement
     *
     * @param node The Python AST assignment node
     *
     * @note virtual, override
     */
    virtual void generate_assign(const AST_Node *node) override final;

    /**
     * @brief Generates PHP's function definition
     *
     * @param node The Python AST node representing the function definition
     * @param is_method Whether the function is a method of a class
     *
     * @note virtual, override
     */
    virtual void generate_function_def(const AST_Node *node, bool is_method = false) override final;

    /**
     * @brief Generates PHP's function parameters
     *
     * @param params The Python AST node representing the function parameters
     *
     * @note virtual, override
     */
    virtual void generate_function_params(const AST_Node *params) override final;

    /**
     * @brief Generates PHP's class definition
     *
     * @param call The Python AST node representing the class definition
     *
     * @note virtual, override
     */
    virtual void generate_class_def(const AST_Node *class_def) override final;

    /**
     * @brief Generates binary operator in PHP
     *
     * @param call The Python AST node with the operator
     *
     * @note virtual, override
     */
    virtual void generate_bin_op(const AST_Node *node) override final;

    /**
     * @brief Generates unary operator in PHP
     *
     * @param call The Python AST node with the operator
     *
     * @note virtual, override
     */
    virtual void generate_unary_op(const AST_Node *node) override final;

    /**
     * @brief Generates if statement in PHP
     *
     * @param call The Python AST node containing the if statement
     *
     * @note virtual, override
     */
    virtual void generate_if_statement(const AST_Node *node) override final;

    /**
     * @brief Generates while statement in PHP
     *
     * @param call The Python AST node containing the while statement
     *
     * @note virtual, override
     */
    virtual void generate_while_statement(const AST_Node *node) override final;

    /**
     * @brief Generates try catch finally statement in PHP
     *
     * @param call The Python AST node containing the try catch finally statement
     *
     * @note virtual, override
     */
    virtual void generate_try_catch_finally_statement(const AST_Node *node) override final;

    /**
     * @brief Generates object chain expression in PHP
     *
     * @param node Python AST node with the object chain expression
     *
     * @note virtual, override
     */
    virtual void generate_object_chain(const AST_Node *node) override final;

    /**
     * @brief Generates the foreach loop in PHP
     * @param node The Python for loop in AST node
     *
     * @note virtual, override
     */
    virtual void generate_foreach_loop(const AST_Node *node) override final;

    /**
     * @brief Generates variable starting construct in PHP
     *
     * @param node The Python AST node
     *
     * @note virtual, override
     */
    virtual void generate_var_construct(const AST_Node *node) override final;

    /**
     * @brief Generates PHP's access modifier
     *
     * @param node The Python AST node representing the access modifier
     *
     * @note virtual, override
     */
    virtual void generate_access_mod(const AST_Node *node) override final;

    /**
     * @brief Generates a block of code in PHP
     *
     * @param node The Python AST node with the block of code
     */
    virtual void generate_block(const AST_Node *node) override final;

    /**
     * @brief Generates language specific statements in PHP
     * @note No-op (for now)
     *
     * @param stmt The AST node of that statement
     *
     * @note virtual, override
     */
    virtual void generate_language_specific_statements(const AST_Node *stmt) override final;

    /**
     * @brief Is the given node a `this` keyword?
     *
     * @param node The AST node to check
     * @return Boolean indicating whether the node is a `this` keyword
     *
     * @note virtual, override
     */
    virtual bool is_this(const AST_Node *node) const override final;

    // ************** CUSTOM FUNCTIONS **************//
    /**
     * @brief Transpiles the integer division compound assignment operator
     * @param node The AST node representing the operator (//=)
     *
     */
    inline void generate_intdiv_compount_assign(const AST_Node *node);

    /**
     * @brief Generates the class variables in PHP
     * @param class_variables The vector of class variables to be generated
     * @note First element of the pair is the variable name, second is the symbol table element
     */
    void generate_class_variables(std::vector<std::pair<std::string, const SymtableElement *>> class_variables);

    /**
     * @brief Unmangles the variable name
     * @note Python mangles the variable names for the sake of access specifiers
     *
     * @param var_name The variable name to be unmangled
     * @param spec The access specifier of the variable
     *
     * @return The unmangled variable name
     */
    std::string unmangle_name(const std::string &var_name, AccessSpecifier spec);

    /**
     * @brief Checks if the given Python node corresponds to a triple equals operator
     *
     * @param node The AST node to check
     * @param a Pointer to the left operand
     * @param b Pointer to the right operand
     *
     * @return true if the node is a triple equals operator, false otherwise
     */
    bool check_for_triple_equals(const AST_Node *node, const AST_Node **a, const AST_Node **b);

    /**
     * @brief Generates iterable in PHP that is useable in foreach loop
     *
     * @param node The AST node representing the iterable
     */
    void generate_iterable(const AST_Node *node);

public:
    /**
     * @brief Constructor for the PHPCodeGenerator class
     * @param separator The character used to separate commands in the generated code, default is ';'
     */
    explicit PHPCodeGenerator(char separator = ';');

    /**
     * @brief Constructor for the PHPCodeGenerator class
     * @param output The output stream to write the generated code to
     * @param separator The character used to separate commands in the generated code, default is ';'
     */
    explicit PHPCodeGenerator(std::ostream &output, char separator = ';');

    /**
     * @brief Constructor for the PHPCodeGenerator class
     * @param output_file The name of the output file to write the generated code to
     * @param separator The character used to separate commands in the generated code, default is ';'
     */
    explicit PHPCodeGenerator(const std::string &output_file, char separator = ';');
};

//************** END OF CLASS PHPCodeGenerator **************//
