#include "semantics/PHPSemanticActions.hpp"
#include <vector>
#include <functional>

bool PHPSemanticActions::is_object_property(const AST_Node *expression) const
{
    std::function<bool(const AST_Node *)> only_object_property_chain = [&only_object_property_chain](const AST_Node *expr)
    {
        if (expr == nullptr)
        {
            return false;
        }

        if (expr->get_type() != AST_Node::NodeType::IDENTIFIER)
        {
            return false;
        }

        if (expr->get_children_count() == 0)
        {
            return true;
        }

        return only_object_property_chain(expr->get_leftmost_child());
    };

    return expression->get_type() == AST_Node::NodeType::VARIABLE && only_object_property_chain(expression->get_leftmost_child());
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

// returns the set of datatypes the LAST object in the chain can have
// Ex: $this->a->b->c, returns possible datatypes of c
std::unordered_set<DataType> PHPSemanticActions::validate_object_chain(const AST_Node *object_chain)
{
    // Current table contains either global or function symbol table
    // Backup class table contains class symbol table or nullptr (if outside class)

    // object_chain->print();

    const AST_Node *lead_obj = object_chain;
    std::unordered_set<DataType> lead_obj_types = {};

    bool previous_this = false;
    if (this->is_this(lead_obj))
    {
        if (this->backup_table() == nullptr)
        {
            throw std::runtime_error("Cannot use $this outside of class");
        }

        lead_obj_types = {DataType(DType::CLASS_INSTANCE, this->backup_table()->get_class_name())};
        previous_this = true;
    }
    else
    {

        lead_obj_types = this->current_table()->get_symbol(lead_obj->get_value()).possible_data_types;
    }

    if (lead_obj_types.size() == 0)
    {
        throw std::runtime_error("Object " + lead_obj->get_value() + " has no data types");
    }

    do
    {
        std::unordered_set<DataType> new_types = {};
        // Lead object types has maximum of 2 elements

        // std::cout << "checking data types of object " << lead_obj->get_value() << std::endl;

        if (lead_obj->get_rightmost_child()->get_type() != AST_Node::NodeType::IDENTIFIER)
        {
            break;
        }

        bool no_class_instance = true;
        bool possibly_null = false;

        for (const DataType &dt : lead_obj_types)
        {
            if (dt.type_name != DType::CLASS_INSTANCE)
            {
                if (dt.type_name == DType::NIL)
                {
                    possibly_null = true;
                }
                continue;
            }
            no_class_instance = false;

            const std::string &instance_of = dt.additional_info.value();

            ClassSymbolTable *class_table = this->global_table().get_class_symbol_table(instance_of);

            if (class_table == nullptr)
            {
                throw std::runtime_error("Class " + instance_of + " not found");
            }

            const AST_Node *prop = lead_obj->get_rightmost_child();

            if (!class_table->variable_exists(prop->get_value()))
            {
                throw std::runtime_error("Property " + prop->get_value() + " not found in class " + instance_of);
            }

            if (!class_table->member_accessible(prop->get_value(), previous_this))
            {
                throw std::runtime_error("Property " + prop->get_value() + " is not accessible");
            }

            const SymtableElement &elem = class_table->get_symbol(prop->get_value());

            new_types.insert(elem.possible_data_types.begin(), elem.possible_data_types.end());
        }

        lead_obj_types = new_types;

        if (no_class_instance)
        {
            throw std::runtime_error("Object " + lead_obj->get_value() + " is NOT a class instance");
        }
        else if (possibly_null)
        {
            // Warning
            std::cout << "Warning: Object " << lead_obj->get_value() << " is possibly null" << std::endl;
        }

        lead_obj = lead_obj->get_rightmost_child();

        previous_this = false;

    } while (lead_obj->get_children_count() > 0);

    // for (const DataType &dt : lead_obj_types)
    // {
    //     std::cout << "final types are " << dt << std::endl;
    // }

    return lead_obj_types;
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

    if (this->is_object_property(left_side))
    {
        // We need to check if the object property exists
        this->validate_object_chain(left_side);
    }

    if (right_side->get_type() == Node::ASSIGN)
    {
        // another assignment - recursion
        this->semantic_assign(right_side);
    }

    // std::cout << "looking in table" << std::endl;
    // this->current_symbol_table->print();
    this->variables_exist(right_side);
    // Check for potential object properties on the right side and do the same for them

    std::unordered_set<DataType> right_side_types = this->infer_type(expression);

    // disallow things like this->a = "3", where private ?int $a is defined in class
    if (this->is_static_typed(left_side))
    {
        std::unordered_set<DataType> left_side_types = this->infer_type(left_side);
        std::unordered_set<DataType> compatible = this->determine_compatible_set(left_side_types, right_side_types, "=", true);

        if (compatible.size() == 0)
        {
            throw std::runtime_error("Type incompatibility detected in assign");
        }
    }

    if (right_side_types.size() == 0)
    {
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

bool PHPSemanticActions::is_static_typed(const AST_Node *leftside) const
{
    // Logic for checking if leftside of assignment is statically typed
    // TODO: add more
    return is_object_property(leftside);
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

void PHPSemanticActions::semantic_method_def(const AST_Node *definition)
{
    // Logic for semantic method definition
    // We need to check:

    const AST_Node *methodBody = definition->get_rightmost_child();
    const std::string &name = definition->get_leftmost_child()->get_value();

    // this->current_symbol_table = this->global_symbol_table.get_function_symbol_table(name);
    this->set_current_table(this->backup_table()->get_method_symbol_table(name));
    this->perform_semantic_action(methodBody);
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

DataType::DataTypeEnum PHPSemanticActions::determine_type(DataType left, DataType right, const std::string &op, bool strict_assign) const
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
        if (!strict_assign)
        {
            return right_type;
        }
        if (left_type == DType::CLASS_INSTANCE && right_type == DType::CLASS_INSTANCE)
        {
            // Check and potential polymorphism
            if (right.is_polymorphic_assignable(left))
            {
                return right_type;
            }

            return DType::UNKNOWN;
        }

        if (left_type == right_type)
        {
            return left_type;
        }

        if (left_type == DType::FLOAT && right_type == DType::INT)
        {
            return DType::FLOAT; // Allow implicit promotion from INT to FLOAT
        }

        return DType::UNKNOWN;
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
    else if (op == "++" || op == "--")
    {
        return this->determine_type(operand, DataType(DType::INT), op.substr(0, 1));
    }

    return DType::UNKNOWN;
}

void PHPSemanticActions::semantic_class_def(const AST_Node *class_def)
{

    const AST_Node *classBody = class_def->get_rightmost_child();
    const AST_Node *name = class_def->get_leftmost_child();
    ClassSymbolTable *class_table = this->global_table().get_class_symbol_table(name->get_value());

    this->set_backup_table(class_table);
    for (const AST_Node *child : classBody->get_children())
    {
        const AST_Node *rightmost = child->get_rightmost_child();
        if (rightmost != nullptr && rightmost->get_type() == Node::METHOD)
        {
            // Run semantic analysis on FunctionBody
            this->semantic_method_def(rightmost);
        }
    }
    this->set_backup_table(nullptr);
}

bool PHPSemanticActions::is_this(const AST_Node *expression) const
{
    // Logic for checking if expression is 'this'
    return expression != nullptr && expression->get_type() == Node::VARIABLE && expression->get_value() == "this";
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
    {
        this->infer_type(ast);
        break;
    }
    case Node::EXPRESSION:
    {
        this->variables_exist(ast);
        break;
    }
    case Node::BIN_OP:
    case Node::UN_OP:
    {
        // this->variables_exist(ast);
        this->infer_type(ast);
        break;
    }
    case Node::FUNCTION:
    {
        this->semantic_function_def(ast);
        break;
    }
    case Node::METHOD:
    {
        this->semantic_method_def(ast);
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
    case Node::CLASSDEF:
    {
        this->semantic_class_def(ast);
        break;
    }

    default:
        break;
    }
}
