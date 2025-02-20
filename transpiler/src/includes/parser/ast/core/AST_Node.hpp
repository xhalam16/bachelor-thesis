#pragma once
#include <vector>
#include <iostream>
#include <fstream>

class AST_Node
{

public:
    AST_Node() = default;

    virtual bool is_terminal_node() const = 0; // (leaf node)

    virtual void print(std::ostream &os = std::cout, int indent = 0) const = 0;

    virtual void printDot(std::ofstream &file, int &node_id) const = 0;

    virtual AST_Node *clone() const = 0;

    virtual ~AST_Node() = default;
};
