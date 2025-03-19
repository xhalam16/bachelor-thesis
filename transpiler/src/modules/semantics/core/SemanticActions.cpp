#include "semantics/core/SemanticActions.hpp"
#include "utils/StrUtils.hpp"
#include <sstream>

SemanticActions::SemanticActions() : global_symbol_table(GlobalSymbolTable::get_instance()), current_symbol_table(&global_symbol_table), backup_class_table(nullptr)
{
    // this->add_builtin_features();
}

GlobalSymbolTable &SemanticActions::global_table()
{
    return this->global_symbol_table;
}

const GlobalSymbolTable &SemanticActions::global_table() const
{
    return this->global_symbol_table;
}

SymbolTable *SemanticActions::current_table()
{
    return this->current_symbol_table;
}

const SymbolTable *SemanticActions::current_table() const
{
    return this->current_symbol_table;
}

ClassSymbolTable *SemanticActions::backup_table()
{
    return this->backup_class_table;
}

const ClassSymbolTable *SemanticActions::backup_table() const
{
    return this->backup_class_table;
}

void SemanticActions::set_current_table(SymbolTable *symbol_table)
{
    this->current_symbol_table = symbol_table;
}

bool SemanticActions::is_assignable(const AST_Node *expression)
{
    return this->is_variable(expression) || this->is_object_property(expression) || this->is_array_element(expression);
}

bool SemanticActions::variables_exist(const AST_Node *expression_rhs)
{
    if (expression_rhs == nullptr)
        return true;

    switch (expression_rhs->get_type())
    {
    case Node::VARIABLE:
    case Node::ARRAY_ACCESS:
    {
        std::cout << "variables exist? " << expression_rhs->get_value() << std::endl;
        size_t children_count = expression_rhs->get_children_count();

        std::cout << "expressionrhs type is " << static_cast<int>(expression_rhs->get_type()) << std::endl;
        if (children_count == 0 ||
            (children_count == 1 && expression_rhs->get_leftmost_child()->get_type() == Node::UN_OP))
        {
            // plain var

            if (this->is_this(expression_rhs))
                return true;

            if (!this->current_symbol_table->variable_exists(expression_rhs->get_value()))
            {
                throw std::runtime_error("Variable " + expression_rhs->get_value() + " not defined");
                return false;
            }
        }
        // else if (children_count > 0 && (expression_rhs->get_leftmost_child()->get_type() != Node::IDENTIFIER &&
        //                                 expression_rhs->get_leftmost_child()->get_type() != Node::FUNCTION_CALL))
        else if (expression_rhs->get_type() == Node::ARRAY_ACCESS)
        {
            // array access or array access unop
            if (!this->current_symbol_table->variable_exists(expression_rhs->get_value()))
            {
                throw std::runtime_error("Array " + expression_rhs->get_value() + " not defined");
                return false;
            }

            for (size_t i = 0; i < expression_rhs->get_children_count(); i++)
            {
                const AST_Node *array_idx = expression_rhs->get_child(i);
                if (array_idx->get_type() == Node::UN_OP)
                {
                    continue;
                }

                if (!this->variables_exist(array_idx))
                {
                    return false;
                }
            }
        }
        else
        {
            // object chain
            try
            {
                this->validate_object_chain(expression_rhs);
            }
            catch (...)
            {
                throw std::runtime_error("Unknown variable in object property chain detected");
                return false;
            }
        }

        return true;
    }
    case Node::ASSIGN:
    case Node::UN_OP:
        return this->variables_exist(expression_rhs->get_rightmost_child());

    case Node::BIN_OP:
        return this->variables_exist(expression_rhs->get_leftmost_child()) &&
               this->variables_exist(expression_rhs->get_rightmost_child());

    case Node::BOOLEAN:
    case Node::NUMBER:
    case Node::STRING:
        return true;
    case Node::FUNCTION_CALL:
        try
        {
            this->semantic_function_call(expression_rhs);
        }
        catch (...)
        {
            throw;
            return false;
        }

        return true;
        break;

    default:
        return false;
    }
}

bool SemanticActions::value_is_float(const std::string &value) const
{
    // Logic for checking if value is a float
    return StrUtils::contains(value, ".");
}

bool SemanticActions::are_compatible(const DataType &left, const DataType &right, const std::string &op) const
{
    return this->determine_type(left, right, op) != DType::UNKNOWN;
}

bool SemanticActions::is_compatible(const DataType &operand, const std::string &op) const
{
    return this->determine_type(operand, op) != DType::UNKNOWN;
}

std::unordered_set<DataType> SemanticActions::determine_compatible_set(const std::unordered_set<DataType> &left, const std::unordered_set<DataType> &right, const std::string &op, bool strict_assign) const
{
    std::unordered_set<DataType> result;

    for (const DataType &l : left)
    {
        for (const DataType &r : right)
        {
            std::string o = op;
            if (op == "condition" || op == "return")
                o = "=";

            if (op == "[]")
            {
                if ((l.type_name == DType::ARRAY && r.type_name == DType::INT) ||
                    (l.type_name == DType::DICTIONARY && r.type_name == DType::STRING))
                {
                    result.insert(l.get_array_types().begin(), l.get_array_types().end());
                }
                else
                {
                    if (l.type_name == DType::ARRAY || l.type_name == DType::DICTIONARY)
                    {
                        std::cerr << "Warning: Indexing " << l << " with incompatible type " << r << std::endl;
                    }
                    else
                    {
                        std::cerr << "Warning: Type " << l << " is not indexable" << std::endl;
                    }
                }

                continue;
            }

            DType type = this->determine_type(l, r, o, strict_assign);
            if (type != DType::UNKNOWN)
            {
                result.insert(type);
            }
            else
            {
                // if (strict_assign)
                // {
                //     std::ostringstream oss;
                //     oss << "Incompatible types: " << r << " is not assignable to " << l;
                //     throw std::runtime_error(oss.str());
                // }

                std::cerr << "Warning: Incompatible types: " << l << " and " << r << " with operator " << op << std::endl;
            }
        }
    }

    return result;
}

std::unordered_set<DataType> SemanticActions::determine_compatible_set(const std::unordered_set<DataType> &operand, const std::string &op) const
{
    std::unordered_set<DataType> result;

    for (const DataType &oprnd : operand)
    {
        DType type = this->determine_type(oprnd, op);
        if (type != DType::UNKNOWN)
        {
            result.insert(type);
        }
        else
        {
            std::cerr << "Warning: Incompatible type: " << oprnd << " with operator " << op << std::endl;
        }
    }

    return result;
}

std::unordered_set<DataType> SemanticActions::determine_array_types(const AST_Node *array, bool is_dict)
{

    std::unordered_set<DataType> array_types = {};

    for (const AST_Node *child : array->get_children())
    {
        const AST_Node *value = is_dict ? child->get_rightmost_child() : child;
        std::unordered_set<DataType> child_types = this->infer_type(value);
        if (child_types.size() == 0)
        {
            throw std::runtime_error("Type incompatibility detected");
        }

        for (const DataType &type : child_types)
        {
            array_types.insert(type);
        }
    }

    return array_types;
}

std::unordered_set<DataType> SemanticActions::infer_type(const AST_Node *expression)
{
    // returns the set of possible data types of the expression

    if (expression == nullptr)
        return {DataType(DType::UNKNOWN)};

    std::cout << "expression get type is " << static_cast<int>(expression->get_type()) << std::endl;

    switch (expression->get_type())
    {
    case Node::BOOLEAN:
        return {DataType(DType::BOOL)};
    case Node::NUMBER:
        return {DataType(this->value_is_float(expression->get_value()) ? DType::FLOAT : DType::INT)};
    case Node::STRING:
        return {DataType(DType::STRING)};
    case Node::NIL:
        return {DataType(DType::NIL)};
    case Node::VARIABLE:
    case Node::ARRAY_ACCESS:
    {
        // Either is a plain variable, object chain or array access
        // All three can have ++ or -- unary operators at the end
        const AST_Node *un_op = nullptr;
        std::unordered_set<DataType> type_set;
        size_t children_count = expression->get_children_count();
        if (children_count == 0 ||
            (children_count == 1 && expression->get_leftmost_child()->get_type() == Node::UN_OP))
        {
            // plain var or plain var unop
            type_set = this->current_symbol_table->get_symbol(expression->get_value()).get_data_types();

            if (children_count == 1)
            {
                un_op = expression->get_leftmost_child();
            }
        }
        // else if (children_count > 0 && expression->get_leftmost_child()->get_type() != Node::IDENTIFIER && expression->get_leftmost_child()->get_type() != Node::FUNCTION_CALL)
        else if (expression->get_type() == Node::ARRAY_ACCESS)
        {
            // array access or array access unop
            // todo: determine type_set in separate function
            type_set = this->validate_array_access(expression);

            const AST_Node *last_child = expression->get_rightmost_child();
            if (last_child->get_type() == Node::UN_OP)
            {
                un_op = last_child;
            }
        }
        else
        {
            // object chain
            type_set = this->validate_object_chain(expression);

            const AST_Node *furthestright = expression->get_furthest_right_child(Node::FUNCTION_CALL);
            if (furthestright != nullptr && furthestright->get_type() == Node::UN_OP)
            {
                un_op = furthestright;
            }
        }

        if (un_op != nullptr && un_op->get_type() == Node::UN_OP)
        {
            // Object property with unary operator
            std::unordered_set<DataType> compatible = this->determine_compatible_set(type_set, un_op->get_value());
            if (compatible.size() == 0)
            {
                throw std::runtime_error("Type incompatibility detected");
            }

            return compatible;
        }

        return type_set;
    }
    case Node::ASSIGN:
    {

        const std::string &op = expression->get_value();
        if (op == "=")
        {
            return this->infer_type(expression->get_rightmost_child());
        }

        // For syntax sugars it falls through to BIN_OP
    }
    case Node::BIN_OP:
    {
        std::unordered_set<DataType> left = this->infer_type(expression->get_leftmost_child());
        std::unordered_set<DataType> right = this->infer_type(expression->get_rightmost_child());

        const std::string &op = expression->get_value();

        std::unordered_set<DataType> compatible = this->determine_compatible_set(left, right, op);
        if (compatible.size() == 0)
        {
            throw std::runtime_error("Type incompatibility detected");
        }

        return compatible;
    }
    case Node::UN_OP:
    {
        const std::string &_operator = expression->get_value();
        if (_operator == "new")
        {
            return {DataType(DType::CLASS_INSTANCE, expression->get_leftmost_child()->get_value())};
        }

        std::unordered_set<DataType> operand = this->infer_type(expression->get_rightmost_child());

        std::unordered_set<DataType> compatible = this->determine_compatible_set(operand, _operator);
        if (compatible.size() == 0)
        {
            throw std::runtime_error("Type incompatibility detected");
        }
        return compatible;
    }
    case Node::FUNCTION_CALL:
    {
        SymbolTable *table = &this->global_symbol_table;

        const std::string &name = expression->get_value();

        std::unordered_set<DataType> types = table->get_symbol(name).get_data_types();
        return types;
    }
    case Node::ARRAY:
    case Node::DICT:
    {
        bool is_dict = expression->get_type() == Node::DICT;
        DataType arr_type = DataType(is_dict ? DType::DICTIONARY : DType::ARRAY);
        arr_type.set_array_types(this->determine_array_types(expression, is_dict));
        return {arr_type};
    }

    default:
        return {DataType(DType::UNKNOWN)};
    }
}

void SemanticActions::set_backup_table(ClassSymbolTable *symbol_table)
{
    this->backup_class_table = symbol_table;
}

// Private
bool SemanticActions::contains_return(const AST_Node *node) const
{
    if (node == nullptr)
        return false;

    if (this->is_return(node))
        return true;

    if (this->is_loop_block(node))
        return false;

    for (const AST_Node *child : node->get_children())
    {
        if (this->contains_return(child))
            return true;
    }

    return false;
}

void SemanticActions::ensure_return_all_paths(const AST_Node *functionDef) const
{
    // Logic for ensuring all paths in a function return a value

    const std::string &name = functionDef->get_leftmost_child()->get_value();
    const AST_Node *return_type = functionDef->get_children_count() == 4 ? functionDef->get_child(2) : nullptr;
    const AST_Node *functionBody = functionDef->get_rightmost_child();

    if (return_type == nullptr || this->is_void_return_type(return_type))
    {
        return;
    }

    if (functionBody == nullptr || functionBody->get_type() != Node::BLOCK)
        return;

    size_t i = 0;

    while (i < functionBody->get_children_count())
    {
        const AST_Node *child = functionBody->get_child(i);
        if (this->is_return(child))
            return;

        if (this->is_loop_block(child))
        {
            i++;
            continue;
        }

        if (is_if_statement(child))
        {
            bool all_branches_return = true;

            bool has_else = this->is_else_statement(child->get_rightmost_child());

            // else if statements start at index 2
            // else block is always the last

            for (size_t j = 1; j < child->get_children_count(); j++)
            {
                const AST_Node *branch = child->get_child(j);
                // if (!this->is_else_statement(branch) && !this->contains_return(branch))
                // {
                //     // Is elseif / if and does not contain return
                //     branch->print();
                //     throw std::runtime_error("Function " + name + " does not return a value in all code paths");
                // }
                if (!this->contains_return(branch))
                {
                    all_branches_return = false;
                    break;
                }
            }

            if (all_branches_return && has_else)
                return;
        }

        i++;
    }

    throw std::runtime_error("Function " + name + " does not return a value in all code paths");
}

bool SemanticActions::is_inside_loop(const AST_Node *node) const
{
    if (node == nullptr)
        return false;

    if (this->is_loop(node))
        return true;

    return this->is_inside_loop(node->get_parent());
}
