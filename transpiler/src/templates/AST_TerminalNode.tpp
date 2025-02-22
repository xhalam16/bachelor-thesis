

#include "parser/ast/core/AST_TerminalNode.hpp"

template <typename TokenType>
AST_TerminalNode<TokenType>::AST_TerminalNode(const Token<TokenType> &value) : value(value) {}

template <typename TokenType>
bool AST_TerminalNode<TokenType>::is_terminal_node() const
{
    return true;
}

template <typename TokenType>
void AST_TerminalNode<TokenType>::print(std::ostream &os, int indent) const
{
    std::string v = this->is_epsilon_node() ? "ε" : value.get_value();
    os << std::string(indent, ' ') << v << std::endl;
}

template <typename TokenType>
void AST_TerminalNode<TokenType>::printDot(std::ofstream &file, int &node_id) const
{
    std::string v = this->is_epsilon_node() ? "ε" : value.get_value();
    int current_id = node_id++;
    file << "  node" << current_id << " [label=\"" << v << "\", shape=ellipse];\n";
}

template <typename TokenType>
bool AST_TerminalNode<TokenType>::is_epsilon_node() const
{
    return value.get_value().empty() && value.get_type() == TokenType::T_UNKNOWN;
}

template <typename TokenType>
AST_Node *AST_TerminalNode<TokenType>::clone() const
{
    return new AST_TerminalNode<TokenType>(this->value);
}

template <typename TokenType>
const Token<TokenType> &AST_TerminalNode<TokenType>::get_value() const
{
    return value;
}

template <typename TokenType>
bool AST_TerminalNode<TokenType>::is_assignment_operator() const
{
    return this->value.is_any(TokenType::T_ASSIGN, TokenType::T_PLUS_ASSIGN,
                              TokenType::T_MINUS_ASSIGN, TokenType::T_STAR_ASSIGN,
                              TokenType::T_SLASH_ASSIGN);
}
