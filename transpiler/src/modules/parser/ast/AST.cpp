#include "parser/ast/AST.hpp"
#include "utils/VectorUtils.hpp"
#include <fstream>

AST::AST(AST_NonterminalNode *root, bool take_ownership) : root(root)
{
    if (!take_ownership)
    {
        this->root = new AST_NonterminalNode(*root);
    }
}

AST::AST() : root(nullptr) {}

AST::AST(const std::string &root_value)
{
    this->root = new AST_NonterminalNode(root_value);
}

AST::AST(const AST &other)
{

    if (other.root != nullptr)
    {
        this->root = new AST_NonterminalNode(*other.root);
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

const AST_NonterminalNode *AST::get_root() const
{
    return root;
}

AST::~AST()
{
    delete root;
}

void AST::print(std::ostream &os) const
{
    root->print(os);
}

void AST::printDot(const std::string &filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file " + filename);
    }

    file << "digraph AST {\n";
    file << "  node [shape=box];\n";

    int node_id = 0; // Start node numbering from 0
    if (root)
        root->printDot(file, node_id);

    file << "}\n";
    file.close();
}

AST_NonterminalNode *AST::get_most_nonterminal_node_helper(AST_NonterminalNode *node, bool leftmost, std::function<bool(const AST_NonterminalNode *)> constraint) const
{
    if (!node)
    {
        return nullptr;
    }

    if (node->get_children_count() == 0 && constraint(node))
    {
        return node;
    }

    std::vector<AST_Node *> children = node->get_children();

    int start = leftmost ? 0 : children.size() - 1;
    int end = leftmost ? children.size() : -1;
    int step = leftmost ? 1 : -1;
    for (int i = start; i != end; i += step)
    {
        AST_Node *child = children[i];

        if (!child->is_terminal_node())
        {
            AST_NonterminalNode *res = get_most_nonterminal_node_helper(static_cast<AST_NonterminalNode *>(child), leftmost);
            if (res)
                return res;
        }
    }

    return nullptr;
}

AST_NonterminalNode *AST::get_leftmost_nonterminal_node() const
{
    // static cast is safe because we know that the root is a nonterminal node
    return get_most_nonterminal_node_helper(this->root, true);
}

AST_NonterminalNode *AST::get_rightmost_nonterminal_node() const
{
    // static cast is safe because we know that the root is a nonterminal node
    return get_most_nonterminal_node_helper(this->root, false);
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
            this->root = new AST_NonterminalNode(*other.root);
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

void AST::merge(const AST &other)
{
    // finds first leftmost nonterminal node equal to the root of the other AST
    AST_NonterminalNode *leftmost = this->get_most_nonterminal_node_helper(this->root, true, [&other](const AST_NonterminalNode *node)
                                                                           { return node->get_value() == other.root->get_value(); });

    if (!leftmost)
    {
        std::cerr << "Warning: Merge AST was no-op because no common nonterminal node was found" << std::endl;
        return;
    }

    // add other root's children to the leftmost node
    for (AST_Node *child : other.root->get_children())
    {
        leftmost->add_child(child);
    }

    other.root->clear_children(false); // clear children without freeing memory -- they are now owned by the leftmost node
}

void AST::operator+=(const AST &other)
{
    merge(other);
}

std::ostream &operator<<(std::ostream &os, const AST &ast)
{
    ast.print(os);
    return os;
}
