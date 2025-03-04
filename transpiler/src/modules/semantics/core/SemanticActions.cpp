#include "semantics/core/SemanticActions.hpp"
#include "utils/StrUtils.hpp"

SemanticActions::SemanticActions() : global_symbol_table(GlobalSymbolTable::get_instance()), current_symbol_table(&global_symbol_table)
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
        if (!this->current_symbol_table->variable_exists(expression_rhs->get_value()))
        {
            throw std::runtime_error("Variable " + expression_rhs->get_value() + " not defined");
            return false;
        }

        return true;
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

std::unordered_set<DataType> SemanticActions::infer_type(const AST_Node *expression) const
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
    case Node::VARIABLE:
    {
        const SymtableElement &var = this->current_symbol_table->get_symbol(expression->get_value());
        return var.possible_data_types;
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

        std::unordered_set<DataType> result;

        std::string op = expression->get_value();

        for (const DataType &l : left)
        {
            for (const DataType &r : right)
            {
                DType type = this->determine_type(l, r, op);
                if (type != DType::UNKNOWN)
                {
                    result.insert(type);
                }
                else
                {
                    std::cerr << "Warning: Incompatible types: " << l << " and " << r << "with operator " << op << std::endl;
                }
            }
        }

        return result;
    }
    case Node::UN_OP:
    {
        std::unordered_set<DataType> operand = this->infer_type(expression->get_rightmost_child());

        std::unordered_set<DataType> result;

        for (const DataType &op : operand)
        {
            if (this->is_compatible(op, expression->get_value()))
            {
                result.insert(this->determine_type(op, expression->get_value()));
            }
            else
            {
                std::cerr << "Warning: Incompatible type: " << op << std::endl;
            }
        }

        return result;
    }
    default:
        return {DataType(DType::UNKNOWN)};
    }
}
