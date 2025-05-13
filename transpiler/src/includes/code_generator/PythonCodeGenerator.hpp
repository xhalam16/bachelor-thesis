/**
 * @file PythonCodeGenerator.hpp
 * @brief Header file for the PythonCodeGenerator class
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#pragma once

#include "core/CodeGenerator.hpp"

/**
 * @class PythonCodeGenerator
 * @extends CodeGenerator
 *
 * @brief Class representing a code generator for the Python language
 *
 * @details This class generates Python code from PHP AST nodes.
 *
 * @note Python Code Generator = Python is expected to be the target language
 */
class PythonCodeGenerator : public CodeGenerator
{

private:
    /**
     * @brief Helper state flag to determine if enxt assign is part of an expression
     */
    bool assign_in_expression;

    /**
     * @brief Vector of nodes to be incremented/decremented in the postgenerate action
     * @details This is used for postfix increment/decrement operators
     */
    std::vector<const AST_Node *> nodes_to_increment_postgen;

    /**
     * @brief Vector of nodes to be incremented/decremented before return
     */
    std::vector<const AST_Node *> nodes_to_increment_before_return;

    /**
     * @brief Stack of nodes that shall be incremented/decremented at the end of the block
     */
    std::stack<const AST_Node *> nodes_to_increment_block_end;

    /**
     * @brief Helper state flag to determine if the current context is a constructor
     */
    bool in_ctor;

    /**
     * @brief Helper state flag to determine if the current context is a return statement
     */
    bool in_return;

    /**
     * @brief Helper state flag to determine if the current context is a condition
     */
    bool in_condition;

    /**
     * @brief Init function to avoid code duplication, used in constructors
     *
     * @note private, inline
     */
    inline void init();

    /**
     * @brief Generates Python's assign statement
     *
     * @param node The PHP AST assignment node
     *
     * @note virtual, override
     */
    virtual void generate_assign(const AST_Node *node) override final;

    /**
     * @brief Generates Python's function definition
     *
     * @param node The PHP AST node representing the function definition
     * @param is_method Whether the function is a method of a class
     *
     * @note virtual, override
     */
    virtual void generate_function_def(const AST_Node *node, bool is_method = false) override final;

    /**
     * @brief Generates Python's function parameters
     *
     * @param params The PHP AST node representing the function parameters
     *
     * @note virtual, override
     */
    virtual void generate_function_params(const AST_Node *params) override final;

    /**
     * @brief Generates Python's class definition
     *
     * @param call The PHP AST node representing the class definition
     *
     * @note virtual, override
     */
    virtual void generate_class_def(const AST_Node *class_def) override final;

    /**
     * @brief Generates binary operator in Python
     *
     * @param call The PHP AST node with the operator
     *
     * @note virtual, override
     */
    virtual void generate_bin_op(const AST_Node *node) override final;

    /**
     * @brief Generates unary operator in Python
     *
     * @param call The PHP AST node with the operator
     *
     * @note virtual, override
     */
    virtual void generate_unary_op(const AST_Node *node) override final;

    /**
     * @brief Generates if statement in Python
     *
     * @param call The PHP AST node containing the if statement
     *
     * @note virtual, override
     */
    virtual void generate_if_statement(const AST_Node *node) override final;

    /**
     * @brief Generates while statement in Python
     *
     * @param call The PHP AST node containing the while statement
     *
     * @note virtual, override
     */
    virtual void generate_while_statement(const AST_Node *node) override final;

    /**
     * @brief Generates try catch finally statement in Python
     *
     * @param call The PHP AST node containing the try catch finally statement
     *
     * @note virtual, override
     */
    virtual void generate_try_catch_finally_statement(const AST_Node *node) override final;

    /**
     * @brief Generates object chain expression in Python
     *
     * @param node PHP AST node with the object chain expression
     *
     * @note virtual, override
     */
    virtual void generate_object_chain(const AST_Node *node) override final;

    /**
     * @brief Generates return statement in Python
     *
     * @param node The PHP AST node representing the return statement
     *
     * @note virtual, override
     */
    virtual void generate_return_statement(const AST_Node *node) override final;

    /**
     * @brief Generates the foreach loop in Python
     * @param node The PHP for loop in AST node
     *
     * @note virtual, override
     */
    virtual void generate_foreach_loop(const AST_Node *node) override final;

    /**
     * @brief Generates variable starting construct in Python
     *
     * @param node The PHP AST node
     *
     * @note virtual, override
     */
    virtual void generate_var_construct(const AST_Node *node) override final;

    /**
     * @brief Generates Python's access modifier
     *
     * @param node The PHP AST node representing the access modifier
     *
     * @note virtual, override
     */
    virtual void generate_access_mod(const AST_Node *node) override final;

    /**
     * @brief Generates Python's method definition
     *
     * @param node The PHP method definition node
     *
     * @note virtual, override
     */
    virtual void generate_method_def(const AST_Node *node) override final;

    /**
     * @brief Checks if provided operator (in node) is a short-circuiting operator
     *
     * @param node The AST node representing the operator
     *
     * @note virtual, override
     */
    virtual bool is_shortcircuting_op(const AST_Node *node) const override final;

    /**
     * @brief Generates preamble (header) of the generated code
     * @details Generates some comments
     *
     * @note virtual, override
     */
    virtual void preamble() override final;

    /**
     * @brief Generates postamble (footer) of the generated code
     * @details Generates some comments
     *
     * @note virtual, override
     */
    virtual void postamble() override final;

    /**
     * @brief Provides postgenerate action
     * @note Performs late increment/decrement of postfix operators
     *
     * @note virtual, override
     */
    virtual void postgenerate_action() override final;

    /**
     * @brief Translate operator mapping
     * @details This function translates operators from PHP to Python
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
     * @details This function translates identifiers from PHP to Python
     * @param op The identifier to be translated
     *
     * @return The translated identifier
     * @note virtual, override
     *
     */
    virtual std::string translate_identifiers(const std::string &id) override final;

    /**
     * @brief Translate data type mapping
     * @details This function translates data types from PHP to Python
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
     * @details This function translates literals from PHP to Python
     * @param literal The literal to be translated
     *
     * @return The translated literal
     * @note virtual, override
     *
     */
    virtual std::string translate_literals(const std::string &literal) override final;

    /**
     * @brief Translate keywords mapping
     * @details This function translates keywords from PHP to Python
     * @param keyword The keyword to be translated
     *
     * @return The translated keyword
     * @note virtual, override
     *
     */
    virtual std::string translate_keywords(const std::string &keyword) override final;

    /**
     * @brief Translate built-in functions mapping
     * @details This function translates built-in functions from PHP to Python
     * @param node The AST node representing the function call
     *
     * @return true if the function was translated, false otherwise
     * @note virtual, override
     *
     */
    virtual bool translate_built_in_functions(const AST_Node *node) override final;

    /**
     * @brief Converts PHP comment to Python comment
     *
     * @param comment The comment to be converted
     *
     * @note virtual, override
     */
    virtual void transpile_comment(const std::string &comment) override final;

    /**
     * @brief Generates Python multiline comment
     *
     * @param node The AST node representing the comment
     * @note Custom logic because Python does not support multiline comments
     *
     * @note virtual, override
     */
    virtual void generate_ml_comment(const AST_Node *node) override final;

    /**
     * @brief Generates a block of code in Python
     *
     * @param node The PHP AST node with the block of code
     */
    virtual void generate_block(const AST_Node *node) override final;

    /**
     * @brief Generates language specific statements in Python
     * @note For loop, echo alternatives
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

    // ********** CUSTOM FUNCTIONS ********** //
    /**
     * @brief Gets the defined data types for specified class member
     *
     * @return The set of data types for the class member
     */
    const std::unordered_set<DataType> &get_class_member_types(const AST_Node *node);

    /**
     * @brief Generates condition friendly assign using the `:=` operator
     *
     * @param node The AST node representing the assignment
     */
    inline void generate_condition_friendly_assign(const AST_Node *node);

    /**
     * @brief Custom logic for generating condition
     *
     * @param node The condition node
     */
    inline void generate_condition(const AST_Node *node);

    /**
     * @brief Generates the alternative for loop in Python
     *
     * @param node The PHP node representing the for loop
     */
    inline void generate_for_loop(const AST_Node *node);

    /**
     * @brief Generates the echo statement alternative in Python
     *
     * @param node The PHP echo AST node
     */
    inline void generate_echo_statement(const AST_Node *node);

    /**
     * @brief Is provided node a plain variable?
     *
     * @param node The AST node to check
     * @return truthy value representing whether the node is a plain variable
     */
    inline bool is_plain_variable(const AST_Node *node);

    /**
     * @brief Does provided node end with postfix operator?
     *
     * @param node The AST node to check
     * @return truthy value representing whether the node ends with postfix operator
     */
    inline bool ends_with_postfix_op(const AST_Node *node);

    /**
     * @brief Manges name based on provided access specifier
     *
     * @param name The name to mangle
     * @param access_specifier The access specifier to use for mangling
     *
     * @return The mangled name
     */
    inline std::string name_mangle(const std::string &name, AccessSpecifier access_specifier);

    /**
     * @brief Generates the triple equal alternative in Python
     *
     * @param node The PHP triple equal node
     */
    inline void transpile_triple_equal(const AST_Node *node);

    /**
     * @brief Generates the prefix operator alternative in Python
     *
     * @param node The PHP prefix operator node
     * @param walrus Whether to use the walrus operator
     * @note Walrus operator is used for assignment expressions
     */
    inline void transpile_prefix_op(const AST_Node *op, bool walrus = false);

    /**
     * @brief Generates the postfix operator alternative in Python
     *
     * @param node The PHP postfix operator node
     * @param in_expr Whether the postfix operator is used in an expression
     * @param stand_alone Whether the postfix operator is used as a standalone statement
     */
    inline void transpile_postfix_op(const AST_Node *op, bool in_expr = false, bool stand_alone = false);

    /**
     * @brief Checks if the provided operator is a compound assignment operator
     *
     * @param op The operator to check
     * @return true if the operator is a compound assignment operator, false otherwise
     */
    inline bool is_compound_assignment(const std::string &op);

    /**
     * @brief Checks if the provided node is a postfix operator
     *
     * @param node The AST node to check
     * @return true if the node is a postfix operator, false otherwise
     */

    inline bool is_postfix_op(const AST_Node *node);

    /**
     * @brief Runs generate on provided nodes
     *
     * @param nodes The vector of AST nodes to generate
     */

    inline void generate_nodes(std::vector<const AST_Node *> &nodes);

public:
    /**
     * @brief Constructor for the PythonCodeGenerator class
     * @param separator The character used to separate commands in the generated code, default is '\n'
     */
    explicit PythonCodeGenerator(char separator = '\n');

    /**
     * @brief Constructor for the PythonCodeGenerator class
     * @param output The output stream to write the generated code to
     * @param separator The character used to separate commands in the generated code, default is '\n'
     */
    explicit PythonCodeGenerator(std::ostream &output, char separator = '\n');

    /**
     * @brief Constructor for the PythonCodeGenerator class
     * @param output_file The name of the output file to write the generated code to
     * @param separator The character used to separate commands in the generated code, default is '\n'
     */
    explicit PythonCodeGenerator(const std::string &output_file, char separator = '\n');
};

// ************** END OF CLASS PythonCodeGenerator **************//
