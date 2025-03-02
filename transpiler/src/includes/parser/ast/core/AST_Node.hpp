#pragma once
#include <vector>
#include <iostream>
#include <fstream>

class AST_Node
{
public:
    // TODO: possibly generic
    enum class NodeType
    {
        PROGRAM,
        BLOCK,
        BIN_OP,
        UN_OP,
        NUMBER,
        BOOLEAN,
        STRING,
        IDENTIFIER,
        VARIABLE,
        STATEMENT,
        EXPRESSION,
        ACCESS_MODIFIER,
        FUNCTION,
        METHOD,

        UNKNOWN
    };

private:
    static int id_generator();

    int id;
    std::string value;

    NodeType type;

    AST_Node *parent;

    std::vector<AST_Node *> children;

public:
    AST_Node(const std::string &value, const NodeType type = NodeType::UNKNOWN);

    AST_Node(const AST_Node &other);

    AST_Node(AST_Node &&other) noexcept;

    AST_Node &operator=(const AST_Node &other);

    AST_Node &operator=(AST_Node &&other) noexcept;

    void print(std::ostream &os = std::cout, int indent = 0) const;

    void printDot(std::ofstream &file) const;

    ~AST_Node() noexcept;

    void add_child(AST_Node *child);

    void add_children(const std::vector<AST_Node *> &children);

    int get_id() const;

    AST_Node *find_node(const int node_id);

    void set_value(const std::string &value);

    const std::string &get_value() const;

    void override_children(AST_Node *other, bool free_old = true);

    void clear_children(bool free_memory = true);

    NodeType get_type() const;

    void set_type(NodeType type);

    const AST_Node *get_child(int index) const;

    const AST_Node *get_leftmost_child() const;

    const AST_Node *get_rightmost_child() const;

    size_t get_children_count() const;
};
