#include "semantics/PHPSemanticActions.hpp"
#include <vector>

bool PHPSemanticActions::is_object_property(const AST_Node *expression)
{
    // TODO: Implement this
    return false;
}

bool PHPSemanticActions::is_array_element(const AST_Node *expression)
{
    // TODO: Implement this
    return false;
}
bool PHPSemanticActions::is_variable(const AST_Node *expression)
{
    // Logic for checking if expression is a variable
    return expression != nullptr &&
           expression->get_children_count() == 0 &&
           expression->get_type() == AST_Node::NodeType::VARIABLE;
}

bool PHPSemanticActions::has_previous_sibling_of_lhs(const AST_Node *expression)
{
    // Logic for checking if left side of assignment has a previous sibling
    // We need to check:

    const AST_Node *parent = expression->get_parent();
    if (parent == nullptr)
    {
        return false;
    }

    const std::vector<AST_Node *> &children = parent->get_children();
    size_t index = parent->child_index(expression);

    for (size_t i = 0; i < index; i++)
    {
        const AST_Node *child = children[i];
        if (child->eq(expression) && child->get_leftmost_child()->get_value() == expression->get_leftmost_child()->get_value())
        {
            return true;
        }
    }

    return false;
}

void PHPSemanticActions::semantic_assign(const AST_Node *expression)
{
    // Logic for semantic assign
    // We need to check:
    // 1. Is the left side assignable? (variable, object property, array element)
    // 2. Validate left side (using other semantic actions)
    // 3. Infer type of right side and update left side's type

    const AST_Node *left_side = expression->get_leftmost_child();

    const AST_Node *right_side = expression->get_rightmost_child();

    if (!this->is_assignable(left_side))
    {
        throw std::runtime_error("Left side " + left_side->get_value() + " is not assignable");
    }

    if (right_side->get_type() == Node::ASSIGN)
    {
        // another assignment - recursion
        this->semantic_assign(right_side);
    }

    // std::cout << "looking in table" << std::endl;
    // this->current_symbol_table->print();
    this->variables_exist(right_side);

    // TODO: Implement type inference
    std::unordered_set<DataType> right_side_types = this->infer_type(expression);

    if (right_side_types.size() == 0)
    {
        // TODO: Better error message reporting
        throw std::runtime_error("Type incompatibility detected");
    }
    const std::string &id_name = left_side->get_value();
    SymbolTable *curr = this->current_table();

    if (!curr->variable_exists(id_name))
        curr->add_var(left_side->get_value(), right_side_types);
    else
    {
        // Update left side type in symbol table
        // curr->get_symbol(id_name).add_data_types(right_side_types);
        SymtableElement &elem = curr->get_symbol(id_name);
        if (this->has_previous_sibling_of_lhs(expression))
        {
            // In this case we should override the type of the variable
            elem.set_data_types(right_side_types);
        }
        else
        {
            elem.add_data_types(right_side_types);
        }
    }

    // std::cout << "inferred datatype of " << left_side->get_value() << " as " << right_side_type << std::endl;
    // // Update left side type in symbol table
    // this->current_symbol_table.get_symbol(left_side->get_value()).add_data_type(right_side_type);
}

void PHPSemanticActions::ensure_only_in_function()
{
    if (this->current_table()->get_type() != SymbolTable::Type::LOCAL)
    {
        throw std::runtime_error("Return statement outside of function");
    }
}

void PHPSemanticActions::semantic_return(const AST_Node *return_stmt)
{

    // Check if return is in a function
    this->ensure_only_in_function();

    this->perform_semantic_action(return_stmt->get_leftmost_child());
}

void PHPSemanticActions::perform_global_statement(const AST_Node *var)
{
    // Logic for global statement
    // We need to check:
    // 1. Add the variable to the global symbol table
    const std::string &id = var->get_value();

    if (!this->global_table().variable_exists(id))
    {
        throw std::runtime_error("Global variable " + id + " not defined");
    }
    SymtableElement &elem = this->global_table().get_symbol(id);

    this->current_table()->add_reference(id, &elem);
}

void PHPSemanticActions::semantic_global(const AST_Node *global_stmt)
{
    // Logic for semantic global
    // We need to check:
    // 1. Check if global statement is in a function
    // 2. Add the variable to the global symbol table

    this->ensure_only_in_function();

    global_stmt->foreach_child([this](const AST_Node *var)
                               { this->perform_global_statement(var); });
}

void PHPSemanticActions::semantic_function_def(const AST_Node *definition)
{
    // Logic for semantic function definition
    // We need to check:

    const AST_Node *functionBody = definition->get_rightmost_child();
    const std::string &name = definition->get_leftmost_child()->get_value();

    // this->current_symbol_table = this->global_symbol_table.get_function_symbol_table(name);
    this->set_current_table(this->global_table().get_function_symbol_table(name));
    this->perform_semantic_action(functionBody);
    this->set_current_table(&this->global_table());
}

bool PHPSemanticActions::is_assign_op(const std::string &op) const
{
    // Logic for checking if operator is an assignment operator
    return op == "=" || op == "+=" || op == "-=" || op == "*=" || op == "/=";
}

bool PHPSemanticActions::is_relational_op(const std::string &op) const
{
    // Logic for checking if operator is a relational operator
    return op == "==" || op == "!=" || op == "<" || op == ">" || op == "<=" || op == ">=" || op == "===" || op == "!==";
}

bool PHPSemanticActions::is_logical_op(const std::string &op) const
{
    // Logic for checking if operator is a logical operator
    return op == "&&" || op == "||";
}

DataType::DataTypeEnum PHPSemanticActions::determine_type(DataType left, DataType right, const std::string &op) const
{
    // Logic for determining type of binary operation
    // We need to check:
    // 1. Determine type of left and right operands
    // 2. Determine type of operation
    // 3. Return the result type

    DType left_type = left.type_name;
    DType right_type = right.type_name;

    if (op == "=")
    {
        return right_type;
    }
    else if (is_assign_op(op))
    {
        // +=, -=, *=, /=
        DType d = this->determine_type(left, right, op.substr(0, 1));
        return d;
    }

    if (op == "+" || op == "-" || op == "*" || op == "/")
    {

        if (left_type == DType::INT && right_type == DType::INT)
        {
            return DType::INT;
        }
        else if (left_type == DType::FLOAT || right_type == DType::FLOAT)
        {
            return DType::FLOAT;
        }
    }
    else if (is_relational_op(op) || is_logical_op(op))
    {
        return DType::BOOL;
    }
    else if (op == ".")
    {
        if (left_type == DType::STRING || right_type == DType::STRING)
        {
            return DType::STRING;
        }
    }

    return DType::UNKNOWN;
}

DataType::DataTypeEnum PHPSemanticActions::determine_type(DataType operand, const std::string &op) const
{
    // Logic for determining type of unary operation
    // We need to check:
    // 1. Determine type of operand
    // 2. Determine type of operation
    // 3. Return the result type

    if (op == "!")
    {
        return DType::BOOL;
    }

    return DType::UNKNOWN;
}

void PHPSemanticActions::perform_semantic_action(const AST_Node *const &determinant)
{
    // Logic for choosing action based on rule
    // We need to check the rule and perform the appropriate action
    // const AST &program_ast = determinant;
    if (determinant == nullptr)
    {
        // Noop
        // throw std::runtime_error("Internal error: Null determinant in semantic action");
        return;
    }

    const AST_Node *const &ast = determinant;

    std::cout << "performing semantic action on " << ast->get_value() << " with type "
              << static_cast<int>(ast->get_type()) << std::endl;

    Node type = ast->get_type();

    switch (type)
    {
    case Node::ASSIGN:
    {
        this->semantic_assign(ast);
        break;
    }
    case Node::VARIABLE:
    case Node::EXPRESSION:
    {
        this->variables_exist(ast);
        break;
    }
    case Node::BIN_OP:
    case Node::UN_OP:
    {
        this->variables_exist(ast);
        break;
    }
    case Node::FUNCTION:
    {
        this->semantic_function_def(ast);
        break;
    }
    case Node::BLOCK:
    {
        for (size_t i = 0; i < ast->get_children_count(); i++)
        {
            this->perform_semantic_action(ast->get_child(i));
        }
        break;
    }
    case Node::STATEMENT:
    {
        const std::string &val = ast->get_value();
        if (val == "return")
        {
            this->semantic_return(ast);
        }
        else if (val == "global")
        {
            this->semantic_global(ast);
        }
        break;
    }

    default:
        break;
    }
}
