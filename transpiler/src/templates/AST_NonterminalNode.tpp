#include "parser/ast/core/AST_NonterminalNode.hpp"

template <typename TokenType>
std::vector<AST_TerminalNode<TokenType> *> AST_NonterminalNode::get_terminal_nodes()
{
    std::vector<AST_TerminalNode<TokenType> *> terminal_nodes;
    for (auto child : this->children)
    {
        if (!child->is_terminal_node())
        {
            auto nonterminal_node = dynamic_cast<AST_NonterminalNode *>(child);
            auto child_terminal_nodes = nonterminal_node->get_terminal_nodes<TokenType>();
            terminal_nodes.insert(terminal_nodes.end(), child_terminal_nodes.begin(), child_terminal_nodes.end());
        }
        else
        {
            terminal_nodes.push_back(dynamic_cast<AST_TerminalNode<TokenType> *>(child));
        }
    }
    return terminal_nodes;
}
