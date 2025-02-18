#pragma once

#include "AST_Node.hpp"
#include "parser/grammar/Rule.hpp"
#include <string>

class AST_NonterminalNode : public AST_Node
{
    std::string value;

    std::vector<AST_Node *> children;

public:
    explicit AST_NonterminalNode(const std::string &value);

    virtual bool is_terminal_node() const override;

    virtual void print(std::ostream &os = std::cout, int indent = 0) const override;

    virtual void printDot(std::ofstream &file, int &node_id) const override;

    void add_child(AST_Node *child);

    AST_Node *get_child(unsigned index) const;

    const std::vector<AST_Node *> &get_children() const;

    size_t get_children_count() const;

    const std::string &get_value() const;

    void clear_children(bool free = true);

    virtual ~AST_NonterminalNode() override;
};
