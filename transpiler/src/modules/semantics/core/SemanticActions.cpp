#include "semantics/core/SemanticActions.hpp"
#include "utils/StrUtils.hpp"
#include <sstream>

SemanticActions::SemanticActions() : global_symbol_table(GlobalSymbolTable::get_instance()), current_symbol_table(&global_symbol_table), backup_class_table(nullptr)
{
}

GlobalSymbolTable &SemanticActions::global_table()
{
    return this->global_symbol_table;
}

SymbolTable *SemanticActions::current_table()
{
    return this->current_symbol_table;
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
    {
        bool is_var = expression_rhs->get_children_count() > 0 ? expression_rhs->get_leftmost_child()->get_type() != Node::IDENTIFIER
                                                               : true;
        if (!is_var)
        {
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
        else
        {
            if (this->is_this(expression_rhs))
                return true;

            if (!this->current_symbol_table->variable_exists(expression_rhs->get_value()))
            {
                throw std::runtime_error("Variable " + expression_rhs->get_value() + " not defined");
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
            DType type = this->determine_type(l, r, op, strict_assign);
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

std::unordered_set<DataType> SemanticActions::infer_type(const AST_Node *expression)
{
    // returns the set of possible data types of the expression

    if (expression == nullptr)
        return {DataType(DType::UNKNOWN)};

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
    {
        bool is_var = expression->get_children_count() > 0 ? expression->get_leftmost_child()->get_type() != Node::IDENTIFIER
                                                           : true;

        const auto &type_set = is_var ? this->current_symbol_table->get_symbol(expression->get_value()).possible_data_types
                                      : this->validate_object_chain(expression);

        const AST_Node *furthest_right = expression->get_furthest_right_child();

        if (furthest_right != nullptr && furthest_right->get_type() == Node::UN_OP)
        {
            // Object property with unary operator
            std::unordered_set<DataType> compatible = this->determine_compatible_set(type_set, furthest_right->get_value());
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
        std::unordered_set<DataType> operand = this->infer_type(expression->get_rightmost_child());

        std::unordered_set<DataType> compatible = this->determine_compatible_set(operand, expression->get_value());
        if (compatible.size() == 0)
        {
            throw std::runtime_error("Type incompatibility detected");
        }
        return compatible;
    }
    default:
        return {DataType(DType::UNKNOWN)};
    }
}

ClassSymbolTable *SemanticActions::backup_table()
{
    return this->backup_class_table;
}

void SemanticActions::set_backup_table(ClassSymbolTable *symbol_table)
{
    this->backup_class_table = symbol_table;
}
