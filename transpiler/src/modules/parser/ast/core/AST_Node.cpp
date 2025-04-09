#include "parser/ast/core/AST_Node.hpp"
#include "utils/VectorUtils.hpp"
#include "utils/StrUtils.hpp"

int AST_Node::id_generator()
{
    static int id = 0;
    return id++;
}

AST_Node::AST_Node(const std::string &value, const NodeType type) : id(id_generator()), value(value), type(type), parent(nullptr)
{
}

AST_Node::AST_Node(const AST_Node &other) : id(id_generator()), value(other.value), type(other.type), parent(nullptr)
{
    for (const auto &child : other.children)
    {
        // Perform deep copy
        // this->children.push_back(new AST_Node(*child));
        this->add_child(new AST_Node(*child));
    }
}

AST_Node::AST_Node(AST_Node &&other) noexcept
    : id(id_generator()), value(std::move(other.value)), type(std::move(other.type)), parent(nullptr),
      children(std::move(other.children))
{
    for (auto &child : this->children)
    {
        child->parent = this;
    }

    other.children.clear();
    other.parent = nullptr;
}

// Note keeps the id of the original node
AST_Node &AST_Node::operator=(const AST_Node &other)
{
    if (this != &other)
    {
        this->value = other.value;
        this->type = other.type;

        // Clear existing children
        for (auto &child : this->children)
        {
            delete child;
        }
        this->children.clear();

        // Perform deep copy
        for (const auto &child : other.children)
        {
            this->add_child(new AST_Node(*child));
        }

        this->parent = other.parent;
        // this->id = other.id;
    }

    return *this;
}

// Note keeps the id of the original node
AST_Node &AST_Node::operator=(AST_Node &&other) noexcept
{
    if (this != &other)
    {
        this->value = std::move(other.value);
        this->type = std::move(other.type);

        // Clear existing children
        for (auto &child : this->children)
        {
            delete child;
        }
        this->children.clear();

        // Move children
        this->children = std::move(other.children);
        for (auto &child : this->children)
        {
            child->parent = this;
        }

        other.children.clear();

        this->parent = other.parent;
        // this->id = other.id;
    }

    return *this;
}

void AST_Node::print(std::ostream &os, int indent) const
{
    for (int i = 0; i < indent; i++)
    {
        os << "  ";
    }

    os << value << std::endl;

    for (const auto &child : children)
    {
        child->print(os, indent + 1);
    }
}

void AST_Node::printDot(std::ofstream &file) const
{
    // Print this node
    file << "    " << this->id << " [label=\"" << StrUtils::escape_double_quotes(this->value) << "\"];\n";
    if (this->is_comment())
    {
        file << "    " << this->id << " [label=\"" << StrUtils::escape_double_quotes(this->value) << "\", shape=note, style=filled, fillcolor=lightyellow];\n";
    }

    // Handle comments that come *before all children*
    // for (const auto &comment_pair : this->comments)
    // {
    //     if (comment_pair.first == nullptr)
    //     {
    //         const AST_Node *comment = comment_pair.second;
    //         file << "    " << this->id << " -> " << comment->id << " [style=dotted,label=\"comment\"];\n";
    //         file << "    " << comment->id << " [label=\"" << StrUtils::escape_double_quotes(comment->value) << "\", shape=note, style=filled, fillcolor=lightyellow];\n";
    //         comment->printDot(file);
    //     }
    // }

    // Map children to detect their order and attach comments in the right spots
    for (const AST_Node *child : this->get_children_mixed())
    {

        // Then print the child
        if (child)
        {
            file << "    " << this->id << " -> " << child->id;
            if (child->is_comment())
            {
                file << " [style=dotted]";
            }
            file << ";\n";

            child->printDot(file);
        }

        // First, print comments that come *before* this child
        // for (const auto &comment_pair : this->comments)
        // {
        //     if (comment_pair.first == child)
        //     {
        //         const AST_Node *comment = comment_pair.second;
        //         file << "    " << this->id << " -> " << comment->id << " [style=dotted,label=\"comment\"];\n";
        //         file << "    " << comment->id << " [label=\"" << StrUtils::escape_double_quotes(comment->value) << "\", shape=note, style=filled, fillcolor=lightyellow];\n";
        //         comment->printDot(file); // If comment has children (like doc comments), recurse
        //     }
        // }
    }
}

void AST_Node::add_child(AST_Node *child)
{
    child->parent = this;

    if (child->get_type() == NodeType::COMMENT || child->get_type() == NodeType::ML_COMMENT)
    {
        this->add_comment(child);
        return;
    }

    children.push_back(child);
}

void AST_Node::add_child(AST_Node *child, size_t index)
{
    if (index > children.size())
    {
        throw std::out_of_range("Index out of range");
    }

    child->parent = this;
    children.insert(children.begin() + index, child);
}

void AST_Node::add_children(const std::vector<AST_Node *> &children)
{
    for (auto &child : children)
    {
        this->add_child(child);
    }
}

int AST_Node::get_id() const
{
    return this->id;
}

AST_Node *AST_Node::find_node(const int node_id)
{
    if (this->id == node_id)
    {
        return this;
    }

    for (AST_Node *&child : this->children)
    {
        AST_Node *found = child->find_node(node_id);
        if (found != nullptr)
        {
            return found;
        }
    }

    return nullptr;
}

void AST_Node::set_value(const std::string &value)
{
    this->value = value;
}

const std::string &AST_Node::get_value() const
{
    return this->value;
}

void AST_Node::clear_children(bool free_memory)
{
    if (free_memory)
    {
        for (auto &child : this->children)
        {
            delete child;
        }
        // Note: Overloaded delete operator will remove the node from the parent's children
        // So no need to explicitly clear
    }
    else
    {
        this->children.clear();
    }
}

void AST_Node::override_children(AST_Node *other, bool free_old)
{
    if (free_old)
    {
        this->clear_children();
    }

    this->children = other->children;
}

AST_Node::NodeType AST_Node::get_type() const
{
    return this->type;
}

void AST_Node::set_type(NodeType type)
{
    this->type = type;
}

AST_Node::~AST_Node() noexcept
{

    // it removes itself from the parent's children
    if (this->parent == nullptr)
        return;
    std::vector<AST_Node *> &children = this->parent->children;

    // remove this node from the parent's children
    VectorUtils::remove_elem(children, this);
}

const AST_Node *AST_Node::get_child(int index) const
{
    return this->children[index];
}

const AST_Node *AST_Node::get_leftmost_child() const
{
    if (this->children.empty())
    {
        return nullptr;
    }

    return this->children.front();
}

const AST_Node *AST_Node::get_rightmost_child() const
{
    if (this->children.empty())
    {
        return nullptr;
    }

    return this->children.back();
}

size_t AST_Node::get_children_count(bool include_comments) const
{
    size_t addon = include_comments ? this->comments.size() : 0;

    return this->children.size() + addon;
}

AST_Node *AST_Node::get_furthest_parent()
{
    AST_Node *parent = this->parent;
    while (parent->parent != nullptr)
    {
        parent = parent->parent;
    }
    return parent;
}

const AST_Node *AST_Node::get_furthest_right_child(NodeType stop_when) const
{
    if (this->children.empty())
    {
        return nullptr;
    }

    std::function<const AST_Node *(const AST_Node *)> get_rightmost_child =
        [&get_rightmost_child, stop_when](const AST_Node *node)
    {
        // if (node->children.empty())
        // {
        //     return node;
        // }

        // return get_rightmost_child(node->get_rightmost_child());
        if (node->children.empty() || node->type == stop_when)
        {
            return node;
        }

        return get_rightmost_child(node->get_rightmost_child());
    };

    return get_rightmost_child(this);
}

void AST_Node::foreach_child(const std::function<void(const AST_Node *)> &callback) const
{
    for (const auto &child : this->children)
    {
        callback(child);
    }
}

void AST_Node::inorder_traversal(const std::function<void(const AST_Node *)> &callback) const
{
    for (const auto &child : this->children)
    {
        child->inorder_traversal(callback);
    }

    callback(this);
}

const AST_Node *AST_Node::get_parent() const
{
    return this->parent;
}

bool AST_Node::operator==(const AST_Node &other) const
{
    return this->id == other.id;
}

size_t AST_Node::child_index(const AST_Node *child) const
{
    for (size_t i = 0; i < this->children.size(); i++)
    {
        if (this->children[i] == child)
        {
            return i;
        }
    }

    throw std::runtime_error("Child not found in parent");
}

const std::vector<AST_Node *> &AST_Node::get_children() const
{
    return this->children;
}

bool AST_Node::eq(const AST_Node *other) const
{
    bool condition = this->value == other->value &&
                     this->type == other->type &&
                     this->children.size() == other->children.size();

    return condition;
}

void AST_Node::transfer_children_to_parent()
{
    for (auto &child : this->children)
    {
        this->parent->add_child(child);
    }

    this->children.clear();
}

AST_Node *AST_Node::get_grandparent()
{
    if (this->parent == nullptr)
    {
        return nullptr;
    }

    return this->parent->parent;
}

void AST_Node::add_comment(const AST_Node *comment)
{
    const AST_Node *last_child = this->get_rightmost_child();

    this->comments.push_back(std::make_pair(last_child, comment));
}

std::vector<const AST_Node *> AST_Node::get_children_mixed() const
{
    std::vector<const AST_Node *> mixed_children;
    // Leading comments
    for (const auto &comment_pair : this->comments)
    {
        if (comment_pair.first == nullptr)
        {
            mixed_children.push_back(comment_pair.second);
        }
    }

    for (const auto &child : this->children)
    {
        mixed_children.push_back(child);

        for (const auto &comment_pair : this->comments)
        {
            if (comment_pair.first == child)
            {
                mixed_children.push_back(comment_pair.second);
            }
        }
    }

    return mixed_children;
}

constexpr bool AST_Node::is_comment() const
{
    return this->type == NodeType::COMMENT || this->type == NodeType::ML_COMMENT;
}
