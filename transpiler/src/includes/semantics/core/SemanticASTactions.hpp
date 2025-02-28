#pragma once

#include "parser/ast/AST.hpp"
#include "ISemanticAction.hpp"
#include <deque>

class SemanticASTactions : public ISemanticAction
{
protected:
    enum class QDIR
    {
        FRONT,
        BACK
    };

public:
    using Node = AST_Node::NodeType;

private:
protected:
    AST ast; // AST we will be building

    std::deque<AST_Node *> nodes_queue;

    void add_to_queue(AST_Node *node);

    void add_n_to_queue(const std::vector<AST_Node *> &nodes);

    AST_Node *get_from_queue(QDIR dir, bool pop = true);

    AST_Node *get_queue_front(bool pop = true);

    AST_Node *get_queue_back(bool pop = true);

    void pop(SemanticASTactions::QDIR dir = SemanticASTactions::QDIR::FRONT);

    void change_value(const std::string &new_value, Node node_type, QDIR dir, bool pop = true);

    void change_value_front(const std::string &new_value, Node node_type, bool pop = true);

    void change_value_back(const std::string &new_value, Node node_type, bool pop = true);

    void append_tree_node(AST_Node *node, SemanticASTactions::QDIR dir = SemanticASTactions::QDIR::FRONT);

    void print_queue() const;

    template <typename... Children>
    AST_Node *make_tree(const std::string &value, Node type, Children... children);

public:
    SemanticASTactions(const std::string &root_value);

    const AST &get_ast() const;

    ~SemanticASTactions();
};

#include "../templates/SemanticASTactions.tpp"
