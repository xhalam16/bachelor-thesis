#pragma once
#include "AST_Node.hpp"
#include "scanner/token/Token.hpp"

template <typename TokenType>
class AST_TerminalNode : public AST_Node
{
    Token<TokenType> value;

public:
    explicit AST_TerminalNode(const Token<TokenType> &value);

    virtual bool is_terminal_node() const override final;

    virtual void print(std::ostream &os = std::cout, int indent = 0) const override final;

    virtual void printDot(std::ofstream &file, int &node_id) const override final;

    virtual AST_Node *clone() const override final;

    const Token<TokenType> &get_value() const;

    bool is_epsilon_node() const;

    bool is_assignment_operator() const;

    virtual ~AST_TerminalNode() override = default;
};

#include "../templates/AST_TerminalNode.tpp"
