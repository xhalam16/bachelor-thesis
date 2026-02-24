/**
 * @file AST.hpp
 * @brief Header file for the AST class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include "core/AST_Node.hpp"
#include <functional>

/**
 * @class AST
 *
 * @brief Representation of an Abstract Syntax Tree (AST)
 *
 */
class AST
{
    /**
     * @brief Root node of the AST
     */
    AST_Node *root;

    /**
     * @brief Finds a node by its ID within the tree
     */
    AST_Node *find_by_id(const int node_id) const;

public:
    /**
     * @brief Constructor for the tree
     *
     * @param root The root node of the tree
     * @param take_ownership If true, the AST will take ownership of the root node and delete it when the AST is destroyed.
     */
    explicit AST(AST_Node *root, bool take_ownership = true);

    /**
     * @brief Constructor for the tree
     *
     * @param root_value The value of the root node
     */
    explicit AST(const std::string &root_value);

    /**
     * @brief Default constructor for the tree
     *
     * @details Creates an empty AST with no root node (nullptr).
     */
    AST();

    /**
     * @brief Copy constructor for the tree
     */
    AST(const AST &other);

    /**
     * @brief Move constructor for the tree
     *
     * @param other The AST to move from
     */
    AST(AST &&other);

    /**
     * @brief Gets the root node of the tree
     *
     * @return Pointer to the root node
     */
    const AST_Node *get_root() const;

    /**
     * @brief Prints the while tree to the specified output stream
     */
    void print(std::ostream &os = std::cout) const;

    /**
     * @brief Prints the whole tree to the specified output stream
     */
    friend std::ostream &operator<<(std::ostream &os, const AST &ast);

    /**
     * @brief Prints the tree in DOT format to the specified file
     *
     * @param filename The name of the file to write to
     */
    void printDot(const std::string &filename) const;

    /**
     * @brief Clears the tree
     */
    void clear();

    /**
     * @brief Copy assignment operator for the tree
     */
    AST &operator=(const AST &other);

    /**
     * @brief Move assignment operator for the tree
     */
    AST &operator=(AST &&other);

    /**
     * @brief Appends a child node to the specified node in the tree
     */
    void append_child(const int node_id, AST_Node *child);

    /**
     * @brief Appends multiple child nodes to the specified node in the tree
     *
     * @param node_id The ID of the node to append children to
     * @param children The vector of child nodes to append
     */
    void append_children(const int node_id, const std::vector<AST_Node *> &children);

    /**
     * @brief Inserts a child node to the root of the tree
     *
     * @param child The child node to insert
     */
    void insert_root_child(AST_Node *child);

    /**
     * @brief Destructor for the tree
     */
    ~AST();
};
