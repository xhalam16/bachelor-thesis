#pragma once
#include <vector>
#include <iostream>
#include <fstream>
#include <optional>
#include "preprocessor/Comment.hpp"

class AST_Node
{
public:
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
    static int id_generator();

    int id;

    std::string value;

    mutable std::string meta_value;

    NodeType type;

    AST_Node *parent;

    std::vector<AST_Node *> children;

    // vector of (x, y) pairs, where x is the pointer to _preceding_ child node
    // (x is from the children vector)
    // and y is the comment
    std::vector<std::pair<const AST_Node *, const AST_Node *>> comments;

public:
    std::string type_to_string() const;

    AST_Node(const std::string &value, const NodeType type = NodeType::UNKNOWN);

    AST_Node(const AST_Node &other);

    AST_Node(AST_Node &&other) noexcept;

    AST_Node &operator=(const AST_Node &other);

    AST_Node &operator=(AST_Node &&other) noexcept;

    bool operator==(const AST_Node &other) const;

    void print(std::ostream &os = std::cout, int indent = 0) const;

    void printDot(std::ofstream &file) const;

    std::string to_string() const;

    friend std::ostream &operator<<(std::ostream &os, const AST_Node &node);

    ~AST_Node() noexcept;

    void add_child(AST_Node *child);

    void add_child(AST_Node *child, size_t index);

    void add_children(const std::vector<AST_Node *> &children);

    int get_id() const;

    AST_Node *find_node(const int node_id);

    AST_Node *get_furthest_parent();

    void set_value(const std::string &value);

    const std::string &get_value() const;

    std::string get_value_lower() const;

    void override_children(AST_Node *other, bool free_old = true);

    void clear_children(bool free_memory = true);

    NodeType get_type() const;

    void set_type(NodeType type);

    const AST_Node *get_child(int index) const;

    const AST_Node *get_leftmost_child() const;

    const AST_Node *get_rightmost_child() const;

    const AST_Node *get_furthest_right_child(NodeType stop_when = NodeType::UNKNOWN) const;

    AST_Node *get_furthest_right_child(NodeType stop_when = NodeType::UNKNOWN);

    // The callback does NOT modify children
    void foreach_child(const std::function<void(const AST_Node *)> &callback) const;

    void inorder_traversal(const std::function<void(const AST_Node *)> &callback) const;

    void postorder_traversal(const std::function<void(const AST_Node *)> &callback) const;

    void preorder_traversal(const std::function<void(const AST_Node *)> &callback) const;

    size_t get_children_count(bool include_comments = false) const;

    const AST_Node *get_parent() const;

    AST_Node *get_grandparent();

    size_t child_index(const AST_Node *child) const;

    const std::vector<AST_Node *> &get_children() const;

    bool eq(const AST_Node *other) const;

    void transfer_children_to_parent();

    void add_comment(const AST_Node *comment);

    std::vector<const AST_Node *> get_children_mixed() const;

    constexpr bool is_comment() const;

    void set_meta_value(const std::string &meta_value) const;

    const std::string &get_meta_value() const;

    const std::string &get_meta_or_val() const;

    bool equals(const AST_Node *other) const;

    void remove_self_from_parent(bool destroy_itself = true);
};
