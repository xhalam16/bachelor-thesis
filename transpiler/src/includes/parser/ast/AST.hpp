#pragma once
#include "core/AST_Node.hpp"
#include "core/AST_NonterminalNode.hpp"
#include "core/AST_TerminalNode.hpp"
#include <functional>

class AST
{
    AST_NonterminalNode *root;

    AST_NonterminalNode *get_most_nonterminal_node_helper(AST_NonterminalNode *node, bool leftmost, std::function<bool(const AST_NonterminalNode *)> constraint = [](const AST_NonterminalNode *)
                                                                                                    { return true; }) const;

public:
    // root MUST be a nonterminal node
    AST(AST_NonterminalNode *root, bool take_ownership = true);

    explicit AST(const std::string &root_value);

    // root will be nullptr
    AST();

    // copy constructor
    AST(const AST &other);

    // move constructor
    AST(AST &&other);

    const AST_NonterminalNode *get_root() const;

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

    // Leftmost _derivable_ nonterminal node
    AST_NonterminalNode *get_leftmost_nonterminal_node() const;

    AST_NonterminalNode *get_rightmost_nonterminal_node() const;
};
