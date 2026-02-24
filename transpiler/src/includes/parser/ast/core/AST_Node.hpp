/**
 * @file AST_Node.hpp
 * @brief Header file for the AST_Node class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include <vector>
#include <iostream>
#include <fstream>
#include <optional>
#include <functional>
#include "preprocessor/Comment.hpp"

/**
 * @class AST_Node
 *
 * @brief Representation of a node in the Abstract Syntax Tree (AST)
 *
 */
class AST_Node
{
public:
    /**
     * @enum NodeType
     *
     * @brief Enumeration of AST node types
     *
     */
    enum class NodeType
    {
        PROGRAM,
        BLOCK,
        BIN_OP,
        UN_OP,
        ASSIGN,
        NUMBER,
        BOOLEAN,
        STRING,
        NIL,
        ARRAY, // Literals
        DICT,

        ARRAY_ACCESS,
        IDENTIFIER,
        VARIABLE,
        STATEMENT,
        EXPRESSION,
        CONDITION,
        ACCESS_MODIFIER,
        FUNCTION,
        FUNCTION_PARAMS,
        FUNCTION_ARGS,
        FUNCTION_CALL,
        CLASSDEF,
        METHOD,
        DATATYPE,
        DATATYPE_CLASS,
        KEY,
        COMMENT,
        ML_COMMENT,

        UNKNOWN
    };

private:
    /**
     * @brief Static variable to generate unique IDs for AST nodes
     */
    static int id_generator();

    /**
     * @brief Unique ID of the AST node
     */
    int id;

    /**
     * @brief Value of the AST node
     */
    std::string value;

    /**
     * @brief Meta value of the AST node
     *
     * @details This is used for storing additional information about the node.
     *
     * @note This is mutable to allow modification in const methods.
     */
    mutable std::string meta_value;

    /**
     * @brief Type of the AST node
     */
    NodeType type;

    /**
     * @brief Parent node of the AST node
     */
    AST_Node *parent;

    /**
     * @brief The node's children
     */
    std::vector<AST_Node *> children;

    /**
     * @brief Vector of comments associated with the AST node
     *
     * @note Vector of pairs, where the first element is a pointer to _preceding_ child node
     * and the second element is the comment node.
     */
    std::vector<std::pair<const AST_Node *, const AST_Node *>> comments;

public:
    /**
     * @brief Returns node type as a string
     *
     * @return String representation of the node type
     */
    std::string type_to_string() const;

    /**
     * @brief Constructor for AST_Node
     *
     * @param value The value of the node
     * @param type The type of the node (default is UNKNOWN)
     */
    explicit AST_Node(const std::string &value, const NodeType type = NodeType::UNKNOWN);

    /**
     * @brief Copy constructor for AST_Node
     *
     * @param other The node to copy
     */
    AST_Node(const AST_Node &other);

    /**
     * @brief Move constructor for AST_Node
     *
     * @param other The node to move
     */
    AST_Node(AST_Node &&other) noexcept;

    /**
     * @brief Copy assignment operator for AST_Node
     *
     * @param other The node to copy
     * @return Reference to the current node
     */
    AST_Node &operator=(const AST_Node &other);

    /**
     * @brief Move assignment operator for AST_Node
     *
     * @param other The node to move
     * @return Reference to the current node
     */
    AST_Node &operator=(AST_Node &&other) noexcept;

    /**
     * @brief Equality operator for AST_Node
     *
     * @param other The node to compare with
     * @return True if the nodes are equal, false otherwise
     */
    bool operator==(const AST_Node &other) const;

    /**
     * @brief Prints the node to specified stream
     *
     * @param os The output stream to print to (default is std::cout)
     * @param indent The indentation level (default is 0)
     *
     *
     */
    void print(std::ostream &os = std::cout, int indent = 0) const;

    /**
     * @brief Prints the node in DOT format
     *
     * @param file The output file stream to print to
     */
    void printDot(std::ofstream &file) const;

    /**
     * @brief Converts the node to a string representation
     *
     * @return String representation of the node
     */
    std::string to_string() const;

    /**
     * @brief Prints the node to specified stream
     *
     * @param os The output stream to print to (default is std::cout)
     * @return Reference to the output stream
     *
     * @note Uses to_string() method to get the string representation of the node
     */
    friend std::ostream &operator<<(std::ostream &os, const AST_Node &node);

    /**
     * @brief Adds a child node
     *
     * @param child The child node to add
     */
    void add_child(AST_Node *child);

    /**
     * @brief Adds a child node at a specific index
     *
     * @param child The child node to add
     * @param index The index to add the child at
     */
    void add_child(AST_Node *child, size_t index);

    /**
     * @brief Adds multiple child nodes
     *
     * @param children The vector of child nodes to add
     */
    void add_children(const std::vector<AST_Node *> &children);

    /**
     * @brief Gets the unique ID of the node
     *
     * @return Node's ID
     */
    int get_id() const;

    /**
     * @brief Finds a node by its ID
     *
     * @param node_id The ID of the node to find
     * @return Pointer to the found node, or nullptr if not found
     */
    AST_Node *find_node(const int node_id);

    /**
     * @brief Sets the value of the node
     *
     * @param value The new value
     */
    void set_value(const std::string &value);

    /**
     * @brief Gets the value of the node
     *
     * @return The value of the node
     */
    const std::string &get_value() const;

    /**
     * @brief Gets the value of the node in lowercase
     *
     * @return The lowercase value of the node
     */
    std::string get_value_lower() const;

    /**
     * @brief Overrides own children with another node's children
     *
     * @param other The node to override with
     * @param free_old Whether to free memory of the current children (default is true)
     *
     */
    void override_children(AST_Node *other, bool free_old = true);

    /**
     * @brief Clears the children of the node
     *
     * @param free_memory Whether to free memory of the children (default is true)
     */
    void clear_children(bool free_memory = true);

    /**
     * @brief Gets the type of the node
     *
     * @return The type of the node
     */
    NodeType get_type() const;

    /**
     * @brief Sets the type of the node
     *
     * @param type The new type
     */
    void set_type(NodeType type);

    /**
     * @brief Gets a child at a specific index
     *
     * @param index The index of the child
     * @return Pointer to the child node
     */
    const AST_Node *get_child(int index) const;

    /**
     * @brief Gets the leftmost child of the node
     *
     * @return Pointer to the leftmost child node
     */
    const AST_Node *get_leftmost_child() const;

    /**
     * @brief Gets the rightmost child of the node
     *
     * @return Pointer to the rightmost child node
     */
    const AST_Node *get_rightmost_child() const;

    /**
     * @brief Gets the furthest right child of the node
     *
     * @note Traverses down the tree until it finds a child of the specified type or a leaf node.
     * @note Always taking the rightmost child.
     *
     * @param stop_when The type of node to stop at (default is UNKNOWN)
     * @return Pointer to the node
     */
    const AST_Node *get_furthest_right_child(NodeType stop_when = NodeType::UNKNOWN) const;

    /**
     * @brief Non-const version of get_furthest_right_child
     */
    AST_Node *get_furthest_right_child(NodeType stop_when = NodeType::UNKNOWN);

    /**
     * @brief Applies a callback function to each child of the node
     *
     * @param callback The callback function to apply
     */
    void foreach_child(const std::function<void(const AST_Node *)> &callback) const;

    /**
     * @brief Applies a callback function to each child of the node in inorder
     *
     * @param callback The callback function to apply
     */
    void inorder_traversal(const std::function<void(const AST_Node *)> &callback) const;

    /**
     * @brief Applies a callback function to each child of the node in postorder
     *
     * @param callback The callback function to apply
     */
    void postorder_traversal(const std::function<void(const AST_Node *)> &callback) const;

    /**
     * @brief Applies a callback function to each child of the node in preorder
     *
     * @param callback The callback function to apply
     */
    void preorder_traversal(const std::function<void(const AST_Node *)> &callback) const;

    /**
     * @brief Gets the number of children of the node
     *
     * @param include_comments Whether to include comments in the count (default is false)
     * @return The number of children
     */
    size_t get_children_count(bool include_comments = false) const;

    /**
     * @brief Gets the node's parent
     *
     * @return const pointer to the parent node
     */
    const AST_Node *get_parent() const;

    /**
     * @brief Gets the node's _grand_parent (parent's parent)
     *
     * @return Pointer to the grandparent node
     */
    AST_Node *get_grandparent();

    /**
     * @brief Looks for a specified child and returns its index
     *
     * @param child The child node to look for
     * @return The index of the child node in the children vector
     * @throws GeneralError if the child is not found
     */
    size_t child_index(const AST_Node *child) const;

    /**
     * @brief Gets the node's children
     *
     * @return const reference to the vector of child nodes
     */
    const std::vector<AST_Node *> &get_children() const;

    /**
     * @brief Less strict comparison of two nodes
     * @note Does not compare IDs, unlike operator==
     *
     * @param other The node to compare with
     *
     * @return True if the nodes are "equal", false otherwise
     */

    bool eq(const AST_Node *other) const;

    /**
     * @brief Transfers all children of the node to its parent
     */
    void transfer_children_to_parent();

    /**
     * @brief Adds a comment to the node
     *
     * @param comment The comment node to add
     */
    void add_comment(const AST_Node *comment);

    /**
     * @brief Gets all children of the node, including comments (which are stored in a separate vector)
     *
     * @return Vector of pointers to child nodes
     */
    std::vector<const AST_Node *> get_children_mixed() const;

    /**
     * @brief Checks if the node is a comment
     *
     * @return Boolean indicating if the node is a comment
     */
    constexpr bool is_comment() const;

    /**
     * @brief Sets the node's meta value
     *
     * @param meta_value The meta value
     */
    void set_meta_value(const std::string &meta_value) const;

    /**
     * @brief Gets the node's meta value
     *
     * @return The meta value
     */
    const std::string &get_meta_value() const;

    /**
     * @brief Gets the node's value, but preferring the meta value if it exists
     *
     * @return The meta value or value of the node
     */
    const std::string &get_meta_or_val() const;

    /**
     * @brief Another equality operator for AST_Node
     *
     * @note This one also checks children recursively
     */
    bool equals(const AST_Node *other) const;

    /**
     * @brief Removes itself from its parent
     *
     * @param destroy_itself Whether to delete itself (default is true)
     * @note This will remove the node from its parent's children vector
     */
    void remove_self_from_parent(bool destroy_itself = true);

    /**
     * @brief Destructor for AST_Node
     */
    ~AST_Node() noexcept;
};
