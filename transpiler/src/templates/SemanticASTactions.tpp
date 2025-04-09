#include "semantics/core/SemanticASTactions.hpp"

template <typename... Children>
AST_Node *SemanticASTactions::make_tree(const std::string &value, Node type, Children... children)
{
    AST_Node *node = new AST_Node(value, type);
    node->add_children({children...});

    this->last_node = node;

    return node;
}
