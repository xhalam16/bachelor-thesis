/**
 * @file SemanticASTactions.tpp
 * @brief Template fuction of the SemanticASTactions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */
#include "semantics/core/SemanticASTactions.hpp"

template <typename... Children>
AST_Node *SemanticASTactions::make_tree(const std::string &value, Node type, Children... children)
{
    AST_Node *node = new AST_Node(value, type);
    node->add_children({children...});

    return node;
}
