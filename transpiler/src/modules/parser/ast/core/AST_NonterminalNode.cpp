#include "parser/ast/core/AST_NonterminalNode.hpp"
#include <iostream>

AST_NonterminalNode::AST_NonterminalNode(const std::string &value) : value(value), children() {}

AST_NonterminalNode::AST_NonterminalNode(const AST_NonterminalNode &other) : value(other.value), children()
{
    for (auto child : other.children)
    {
        this->children.push_back(child->clone());
    }
}

AST_NonterminalNode &AST_NonterminalNode::operator=(const AST_NonterminalNode &other)
{
    if (this != &other)
    {
        this->value = other.value;
        this->clear_children();
        for (auto child : other.children)
        {
            this->children.push_back(child->clone());
        }
    }
    return *this;
}

bool AST_NonterminalNode::is_terminal_node() const
{
    return false;
}

void AST_NonterminalNode::add_child(AST_Node *child)
{
    this->children.push_back(child);
}

AST_Node *AST_NonterminalNode::get_child(unsigned index) const
{
    return this->children[index];
}

AST_Node *AST_NonterminalNode::get_leftmost_child() const
{
    return this->children.front();
}

AST_Node *AST_NonterminalNode::get_rightmost_child() const
{
    return this->children.back();
}

const std::vector<AST_Node *> &AST_NonterminalNode::get_children() const
{
    return this->children;
}

void AST_NonterminalNode::print(std::ostream &os, int indent) const
{
    std::cout << std::string(indent, ' ') << value << std::endl;
    for (auto child : this->children)
    {
        child->print(os, indent + 2);
    }
}

void AST_NonterminalNode::printDot(std::ofstream &file, int &node_id) const
{
    int current_id = node_id++; // Unique ID for this node
    file << "  node" << current_id << " [label=\"" << value << "\"];\n";

    // Iterate over children and recursively print them
    for (const auto &child : children)
    {
        int child_id = node_id; // Save the current node_id for the child
        file << "  node" << current_id << " -> node" << child_id << ";\n";
        child->printDot(file, node_id); // Recurse and update node_id
    }
}

size_t AST_NonterminalNode::get_children_count() const
{
    return this->children.size();
}

const std::string &AST_NonterminalNode::get_value() const
{
    return this->value;
}

void AST_NonterminalNode::clear_children(bool free)
{
    if (free)
    {
        for (auto child : this->children)
        {
            delete child;
        }
    }
    this->children.clear();
}

bool AST_NonterminalNode::is_binary_expression() const
{
    return this->value == "EXPRESSION" && this->children.size() == 3;
}

bool AST_NonterminalNode::is(const std::string &value) const
{
    return this->value == value;
}

AST_NonterminalNode::~AST_NonterminalNode()
{
    for (auto child : this->children)
    {
        delete child;
    }
}

AST_Node *AST_NonterminalNode::clone() const
{
    return new AST_NonterminalNode(*this);
}
