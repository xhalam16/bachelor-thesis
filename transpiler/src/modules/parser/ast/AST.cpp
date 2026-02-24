/**
 * @file AST.cpp
 * @brief Implementation of the AST class
 * @see AST.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#include "parser/ast/AST.hpp"
#include "utils/VectorUtils.hpp"
#include <fstream>
#include "exceptions/Exceptions.hpp"

AST::AST(AST_Node *root, bool take_ownership) : root(root)
{
    if (!take_ownership)
    {
        this->root = new AST_Node(*root);
    }
}

AST::AST() : root(nullptr) {}

AST::AST(const std::string &root_value)
{
    this->root = new AST_Node(root_value, AST_Node::NodeType::PROGRAM);
}

AST::AST(const AST &other)
{

    if (other.root != nullptr)
    {
        this->root = new AST_Node(*other.root);
    }
    else
    {
        this->root = nullptr;
    }
}

AST::AST(AST &&other)
{

    this->root = other.root;
    other.root = nullptr;
}

const AST_Node *AST::get_root() const
{
    return root;
}

AST::~AST()
{
    delete root;
}

void AST::print(std::ostream &os) const
{
    this->root->print(os);
}

void AST::printDot(const std::string &filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw GeneralError("Could not open file " + filename);
    }

    file << "digraph AST {\n";
    file << "  node [shape=box];\n";

    if (root)
        root->printDot(file);

    file << "}\n";
    file.close();
}

void AST::clear()
{
    delete root;
    root = nullptr;
}

AST &AST::operator=(const AST &other)
{
    if (this != &other)
    {
        this->clear();

        if (other.root != nullptr)
        {
            this->root = new AST_Node(*other.root);
        }
        else
        {
            this->root = nullptr;
        }
    }

    return *this;
}

AST &AST::operator=(AST &&other)
{
    if (this != &other)
    {
        this->clear();
        this->root = other.root;
        other.root = nullptr;
    }

    return *this;
}

std::ostream &operator<<(std::ostream &os, const AST &ast)
{
    ast.print(os);
    return os;
}

// private
AST_Node *AST::find_by_id(const int node_id) const
{
    return root->find_node(node_id);
}

void AST::append_child(const int node_id, AST_Node *child)
{
    AST_Node *node = find_by_id(node_id);
    if (node)
    {
        node->add_child(child);
    }
}

void AST::append_children(const int node_id, const std::vector<AST_Node *> &children)
{
    AST_Node *node = find_by_id(node_id);
    if (node)
    {
        node->add_children(children);
    }
}

void AST::insert_root_child(AST_Node *child)
{
    if (this->root)
    {
        this->root->add_child(child);
    }
}
