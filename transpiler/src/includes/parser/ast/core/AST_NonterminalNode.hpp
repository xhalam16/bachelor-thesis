#pragma once

#include "AST_Node.hpp"
#include "parser/grammar/Rule.hpp"
#include "AST_TerminalNode.hpp"
#include <string>

class AST_NonterminalNode : public AST_Node
{
    std::string value;

    std::vector<AST_Node *> children;

public:
    explicit AST_NonterminalNode(const std::string &value);

    // Deep copy constructor
    AST_NonterminalNode(const AST_NonterminalNode &other);

    // Deep copy assignment operator
    AST_NonterminalNode &operator=(const AST_NonterminalNode &other);

    // move constructor
    AST_NonterminalNode(AST_NonterminalNode &&other) = delete;

    // move assignment operator
    AST_NonterminalNode &operator=(AST_NonterminalNode &&other) = delete;

    virtual bool is_terminal_node() const override final;

    virtual void print(std::ostream &os = std::cout, int indent = 0) const override final;

    virtual void printDot(std::ofstream &file, int &node_id) const override final;

    virtual AST_Node *clone() const override final;

    void add_child(AST_Node *child);

    AST_Node *get_child(unsigned index) const;

    AST_Node *get_leftmost_child() const;

    AST_Node *get_rightmost_child() const;

    const std::vector<AST_Node *> &get_children() const;

    size_t get_children_count() const;

    const std::string &get_value() const;

    void clear_children(bool free = true);

    template <typename TokenType>
    const std::vector<const AST_TerminalNode<TokenType> *> get_terminal_nodes() const;

    template <typename TokenType>
    const std::vector<TokenType> get_terminal_nodes_types(bool include_eps = false) const;

    bool is_binary_expression() const;

    bool is(const std::string &value) const;

    virtual ~AST_NonterminalNode() override;
};

#include "../templates/AST_NonterminalNode.tpp"
