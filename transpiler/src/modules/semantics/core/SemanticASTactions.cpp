#include "semantics/core/SemanticASTactions.hpp"

SemanticASTactions::SemanticASTactions(const std::string &root_value) : ast(root_value) {}

const AST &SemanticASTactions::get_ast() const
{
    return this->ast;
}

SemanticASTactions::~SemanticASTactions()
{
    this->ast.clear();
}

AST_Node *SemanticASTactions::get_queue_front(bool pop)
{
    if (this->nodes_queue.empty())
    {
        throw std::runtime_error("Queue is empty");
    }

    AST_Node *front = this->nodes_queue.front();
    if (pop)
    {
        this->nodes_queue.pop_front();
    }

    return front;
}

AST_Node *SemanticASTactions::get_queue_back(bool pop)
{
    if (this->nodes_queue.empty())
    {
        throw std::runtime_error("Queue is empty");
    }

    AST_Node *back = this->nodes_queue.back();
    if (pop)
    {
        this->nodes_queue.pop_back();
    }

    return back;
}

void SemanticASTactions::add_n_to_queue(const std::vector<AST_Node *> &nodes)
{
    for (AST_Node *node : nodes)
    {
        this->add_to_queue(node);
    }
}

void SemanticASTactions::add_to_queue(AST_Node *node)
{
    this->nodes_queue.push_back(node);
}

// Private:
void SemanticASTactions::change_value(const std::string &new_value, Node node_type, QDIR dir, bool pop)
{
    AST_Node *node = dir == QDIR::FRONT ? this->get_queue_front(pop) : this->get_queue_back(pop);

    node->set_value(new_value);
    node->set_type(node_type);
}

void SemanticASTactions::change_value_front(const std::string &new_value, Node node_type, bool pop)
{
    // Changes the value of the front node in the queue
    // If pop is true, the node is popped from the queue
    // Otherwise, the value is changed in place
    this->change_value(new_value, node_type, QDIR::FRONT, pop);
}

void SemanticASTactions::change_value_back(const std::string &new_value, Node node_type, bool pop)
{

    // Changes the value of the back node in the queue
    // If pop is true, the node is popped from the queue
    // Otherwise, the value is changed in place
    this->change_value(new_value, node_type, QDIR::BACK, pop);
}

void SemanticASTactions::pop(SemanticASTactions::QDIR dir)
{
    if (this->nodes_queue.empty())
    {
        return;
    }

    // Pops the front or back node from the queue
    if (dir == SemanticASTactions::QDIR::FRONT)
    {
        this->nodes_queue.pop_front();
    }
    else
    {
        this->nodes_queue.pop_back();
    }
}

void SemanticASTactions::append_tree_node(AST_Node *node, SemanticASTactions::QDIR dir)
{
    // Appends a new node to the front or back of the queue
    // If front_queue is true, the node is appended to the front
    // Otherwise, the node is appended to the back

    if (this->nodes_queue.size() > 0)
    {
        AST_Node *parent = dir == SemanticASTactions::QDIR::FRONT ? this->get_queue_front(false) : this->get_queue_back(false);
        if (parent->get_type() != Node::BLOCK)
        {
            // Pop it
            this->pop(dir);
            parent->set_value(node->get_value());
            parent->set_type(node->get_type());
            parent->override_children(node);
        }
        else
        {
            parent->add_child(node);
        }
    }
    else
    {
        // append to root
        this->ast.insert_root_child(node);
    }
}

void SemanticASTactions::print_queue() const
{
    std::cout << "Queue front: ";
    if (this->nodes_queue.empty())
    {
        std::cout << "EMPTY";
    }
    for (const AST_Node *node : this->nodes_queue)
    {
        std::cout << node->get_value() << " ";
    }
    std::cout << std::endl;
}

AST_Node *SemanticASTactions::get_from_queue(QDIR dir, bool pop)
{
    return dir == QDIR::FRONT ? this->get_queue_front(pop) : this->get_queue_back(pop);
}
