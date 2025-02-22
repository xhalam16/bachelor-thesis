#include "parser/ast/core/AST_NonterminalNode.hpp"

template <typename TokenType>
const std::vector<const AST_TerminalNode<TokenType> *> AST_NonterminalNode::get_terminal_nodes() const
{
    std::vector<const AST_TerminalNode<TokenType> *> terminal_nodes;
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

template <typename TokenType>
const std::vector<TokenType> AST_NonterminalNode::get_terminal_nodes_types(bool include_eps) const
{
    const std::vector<const AST_TerminalNode<TokenType> *> terminal_nodes = this->get_terminal_nodes<TokenType>();

    std::vector<TokenType> terminal_nodes_types;
    for (const AST_TerminalNode<TokenType> *terminal_node : terminal_nodes)
    {
        TokenType type = terminal_node->get_value().get_type();
        if (terminal_node->is_epsilon_node() && !include_eps)
        {
            continue;
        }
        terminal_nodes_types.push_back(type);
    }

    return terminal_nodes_types;
}
