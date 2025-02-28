#pragma once
#include "core/AST_Node.hpp"
#include <functional>

class AST
{
    AST_Node *root;

    AST_Node *find_by_id(const int node_id) const;

public:
    // root MUST be a nonterminal node
    AST(AST_Node *root, bool take_ownership = true);

    explicit AST(const std::string &root_value);

    // root will be nullptr
    AST();

    // copy constructor
    AST(const AST &other);

    // move constructor
    AST(AST &&other);

    const AST_Node *get_root() const;

    ~AST();

    void print(std::ostream &os = std::cout) const;

    friend std::ostream &operator<<(std::ostream &os, const AST &ast);

    void printDot(const std::string &filename) const;

    void clear();

    // copy assignment operator
    AST &operator=(const AST &other);

    // move assignment operator
    AST &operator=(AST &&other);

    void merge(const AST &other);

    // This performs the merge operation in place
    void operator+=(const AST &other);

    void append_child(const int node_id, AST_Node *child);

    void append_children(const int node_id, const std::vector<AST_Node *> &children);

    void insert_root_child(AST_Node *child);
};
