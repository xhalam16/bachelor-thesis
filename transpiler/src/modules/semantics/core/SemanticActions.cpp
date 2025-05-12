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
    return this->is_variable(expression) ||
           (this->is_object_property(expression) && expression->get_furthest_right_child()->get_type() != Node::FUNCTION_CALL) ||
           this->is_array_element(expression);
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
                throw NameError("Variable " + expression_rhs->to_string() + " not defined");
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
                throw NameError("Array " + expression_rhs->to_string() + " not defined");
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
                // std::cout << "Exception: " << e.what() << std::endl;
                // throw NameError("Unknown symbol " + expression_rhs->get_value() + " in object chain");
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
            if (op == "condition" || op == "return" || op == "param")
                o = "=";

            if (op == "[]")
            {
                if ((l.type_name == DType::ARRAY && r.type_name == DType::INT) ||
                    (l.type_name == DType::DICTIONARY && r.type_name == DType::STRING))
                {
                    if (l.get_array_types().size() == 0)
                    {
                        // std::cerr << "Warning: Indexing " << l << " with incompatible type " << r << std::endl;

                        result.insert(DataType());
                    }
                    else
                    {
                        result.insert(l.get_array_types().begin(), l.get_array_types().end());
                    }

                    result.insert(l.get_array_types().begin(), l.get_array_types().end());
                }
                else
                {
                    if (l.type_name == DType::ARRAY || l.type_name == DType::DICTIONARY)
                    {
                        // std::cerr << "Warning: Indexing " << l << " with incompatible type " << r << std::endl;
                        WARN("Indexing " + l.to_string() + " with incompatible type " + r.to_string());
                    }
                    else
                    {
                        // std::cerr << "Warning: Type " << l << " is not indexable" << std::endl;
                        WARN("Type " + l.to_string() + " is not indexable");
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

                // std::cerr << "Warning: Incompatible types: " << l << " and " << r << " with operator " << op << std::endl;
                WARN("Incompatible types: " + l.to_string() + " and " + r.to_string() + " with operator " + op);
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
            // std::cerr << "Warning: Incompatible type: " << oprnd << " with operator " << op << std::endl;
            WARN("Incompatible type: " + oprnd.to_string() + " with operator " + op);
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
            throw TypeError("Type incompatibility detected");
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

    std::cout << "expression get type is " << expression->type_to_string() << std::endl;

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
        std::cout << "CHILDREN COUNT IS " << children_count << std::endl;
        if (children_count == 0 ||
            (children_count == 1 && expression->get_leftmost_child()->get_type() == Node::UN_OP))
        {
            const SymtableElement &e = this->current_symbol_table->get_symbol(expression->get_value());
            if (e.symbol_type.is_function())
            {
                throw TypeError("Function reference " + expression->get_value() + " cannot be used in an expression");
            }
            type_set = e.get_data_types();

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
            std::cout << "OBJECT CHAIN" << std::endl;
            // object chain
            type_set = this->validate_object_chain(expression);

            std::cout << "VALIDATED OBJECT CHAIN" << std::endl;

            std::cout << "typeset empty? " << type_set.empty() << std::endl;
            for (const DataType &type : type_set)
            {
                std::cout << "typeset type is " << type << std::endl;
            }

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
                throw TypeError("Type incompatibility detected in expression " + expression->to_string());
            }

            return compatible;
        }

        return type_set;
    }
    case Node::ASSIGN:
    {

        const std::string &op = expression->get_value();
        if (this->is_pure_assign_op(op))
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

        if (op == "+")
        {
            if (left.find(DataType(DType::STRING)) != left.end() && right.find(DataType(DType::STRING)) != right.end())
            {
                // SPECIAL and HACKY: if both sides are strings, we need to set the operator to concat
                // Saves a lot of trouble in code generation
                // AST_Node *expression_no_const = const_cast<AST_Node *>(expression);
                expression->set_meta_value("concat");
            }
        }

        std::unordered_set<DataType> compatible = this->determine_compatible_set(left, right, op);
        if (compatible.size() == 0)
        {

            throw TypeError("Type incompatibility detected in expression " + expression->to_string());
        }

        return compatible;
    }
    case Node::UN_OP:
    {
        const std::string &_operator = expression->get_value();
        if (this->is_operator_new(_operator))
        {
            return {DataType(DType::CLASS_INSTANCE, expression->get_leftmost_child()->get_value())};
        }

        std::unordered_set<DataType> operand = this->infer_type(expression->get_rightmost_child());

        std::unordered_set<DataType> compatible = this->determine_compatible_set(operand, _operator);
        if (compatible.size() == 0)
        {
            throw TypeError("Type incompatibility detected in expression " + expression->to_string());
        }
        return compatible;
    }
    case Node::FUNCTION_CALL:
    {
        SymbolTable *table = &this->global_symbol_table;

        if (!this->is_operator_new("new"))
        {
            // This basically means that the language has no explicit operator new
            const std::string &func = expression->get_value();
            if (this->global_symbol_table.class_exists(func))
            {
                // its ctor call
                return {DataType(DType::CLASS_INSTANCE, func)};
            }
        }

        const std::string &name = expression->get_value();

        if (name == "enumerate")
        {
            return infer_type(expression->get_child(0));
        }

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
            // index 1 = if body
            // else block is always the last
            const size_t body_index = 1;
            for (size_t j = body_index; j < child->get_children_count(); j++)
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
                    std::cout << "branch does not contain return" << std::endl;
                    branch->print();
                    all_branches_return = false;
                    break;
                }
            }

            if (all_branches_return && has_else)
                return;
        }
        else if (this->is_try_statement(child))
        {
            // Valid <-> return in all catches or finally
            bool has_finally = this->is_finally_statement(child->get_rightmost_child());

            std::cout << "has finally? " << has_finally << std::endl;
            if (has_finally)
            {
                const AST_Node *finally = child->get_rightmost_child();
                if (this->contains_return(finally))
                    return;
            }

            bool all_catches_return = true;

            for (size_t j = 0; j < child->get_children_count(); j++)
            {
                const AST_Node *catch_block = child->get_child(j);
                if (this->is_finally_statement(catch_block))
                    break;

                if (!this->contains_return(catch_block))
                {
                    std::cout << "catch block does not contain return" << std::endl;
                    catch_block->print();
                    all_catches_return = false;
                    break;
                }
            }

            if (all_catches_return)
                return;
        }

        i++;
    }

    std::string subject = "Function";
    const FunctionSymbolTable *curr = static_cast<const FunctionSymbolTable *>(this->current_symbol_table);
    std::cout << "current symbol table type is " << static_cast<int>(this->current_symbol_table->get_type()) << std::endl;
    std::cout << "curr nullptr? " << (curr == nullptr) << std::endl;
    std::string full_name = curr->get_function_fullname();
    std::cout << "full name is " << full_name << std::endl;
    std::cout << "curr is method? " << curr->is_method() << std::endl;
    if (curr->is_method())
    {
        subject = "Method";
    }

    throw ReturnError(subject + " " + full_name + " does not return a value in all code paths");
}

bool SemanticActions::is_inside_loop(const AST_Node *node) const
{
    if (node == nullptr)
        return false;

    if (this->is_loop(node))
        return true;

    return this->is_inside_loop(node->get_parent());
}

bool SemanticActions::is_return(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT && node->get_value() == "return";
}

bool SemanticActions::is_if_statement(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT && node->get_value() == "IfStatement";
}

bool SemanticActions::is_else_statement(const AST_Node *node) const
{
    return node->get_type() == Node::BLOCK && node->get_value() == "Else";
}

bool SemanticActions::is_try_statement(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT &&
           node->get_value() == "TryCatchFinallyStatement";
}

bool SemanticActions::is_finally_statement(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT &&
           node->get_value() == "Finally";
}

bool SemanticActions::is_variable(const AST_Node *expression) const
{
    // Logic for checking if expression is a variable
    return expression != nullptr &&
           expression->get_children_count() == 0 &&
           expression->get_type() == AST_Node::NodeType::VARIABLE;
}

bool SemanticActions::is_object_property(const AST_Node *expression)
{
    std::function<bool(const AST_Node *)> only_object_property_chain = [&only_object_property_chain](const AST_Node *expr)
    {
        if (expr == nullptr)
        {
            return false;
        }
        AST_Node::NodeType type = expr->get_type();

        if (type != AST_Node::NodeType::IDENTIFIER &&
            type != AST_Node::NodeType::FUNCTION_CALL &&
            type != AST_Node::NodeType::ARRAY_ACCESS)
        {
            return false;
        }

        if (type == AST_Node::NodeType::IDENTIFIER)
        {
            // Check if the identifier is a variable
            return expr->get_children_count() == 0;
        }
        else if (type == AST_Node::NodeType::FUNCTION_CALL || type == AST_Node::NodeType::ARRAY_ACCESS)
        {
            // There structures can only appear at the end of the chain
            return true;
        }

        return only_object_property_chain(expr->get_leftmost_child());
    };

    return expression->get_type() == AST_Node::NodeType::VARIABLE && only_object_property_chain(expression->get_leftmost_child());
}

bool SemanticActions::is_array_element(const AST_Node *expression) const
{
    if (expression->get_children_count() == 0)
    {
        return false;
    }

    if (this->is_this(expression))
    {
        const AST_Node *child = expression->get_leftmost_child();
        return is_array_element(child);
    }

    return expression->get_type() == Node::ARRAY_ACCESS;
}

void SemanticActions::semantic_assign(const AST_Node *expression)
{
    // Logic for semantic assign
    // We need to check:
    // 1. Is the left side assignable? (variable, object property, array element)
    // 2. Validate left side (using other semantic actions)
    // 3. Infer type of right side and update left side's type

    const AST_Node *left_side = expression->get_leftmost_child();

    const AST_Node *right_side = expression->get_rightmost_child();

    std::cout << "semantic assign called" << std::endl;
    std::cout << "left side is " << left_side->to_string() << std::endl;

    bool check_left_types = true;

    if (!this->is_assignable(left_side))
    {
        throw ValueError("Left side " + left_side->to_string() + " is not assignable");
    }

    ClassSymbolTable *object_chain_last_ctable = nullptr;

    if (this->is_object_property(left_side))
    {
        // We need to check if the object property exists
        this->validate_object_chain(left_side, &object_chain_last_ctable);
    }
    else if (this->is_array_element(left_side))
    {
        this->validate_array_access(left_side);
        check_left_types = false;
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

    for (const DataType &dt : right_side_types)
    {
        std::cout << "right side type: " << dt << std::endl;
    }

    // disallow things like this->a = "3", where private ?int $a is defined in class
    if (this->is_static_typed(left_side))
    {

        std::unordered_set<DataType> left_side_types = this->infer_type(left_side);
        std::unordered_set<DataType> compatible = this->determine_compatible_set(left_side_types, right_side_types, "=", true);

        if (compatible.size() == 0)
        {
            throw TypeError("Type incompatibility detected in assign " + expression->to_string());
        }
    }

    if (right_side_types.size() == 0)
    {
        throw TypeError("Type incompatibility detected in expression" + expression->to_string());
    }
    else if ((right_side_types.size() == 1 && (*right_side_types.begin()).type_name == DType::VOID))
    {
        throw ValueError("Cannot assign void type in expression " + expression->to_string());
    }
    const std::string &id_name = !this->is_object_property(left_side) ? left_side->get_value()
                                                                      : left_side->get_leftmost_child()->get_value();

    std::cout << "idname is " << id_name << std::endl;
    SymbolTable *curr = object_chain_last_ctable != nullptr ? object_chain_last_ctable : this->current_table();

    if (!curr->variable_exists(id_name))
        curr->add_var(left_side->get_value(), right_side_types);
    else
    {
        // Update left side type in symbol table
        // curr->get_symbol(id_name).add_data_types(right_side_types);
        SymtableElement &elem = curr->get_symbol(id_name);
        std::cout << "\n\n\nelem is " << elem << std::endl;
        if (this->has_previous_sibling_of_lhs(expression) && !this->is_array_element(left_side))
        {
            // In this case we should override the type of the variable
            elem.set_data_types(right_side_types);
        }
        else
        {

            if (this->is_array_element(left_side))
            {
                std::cout << "adding data types to " << id_name << std::endl;
                std::cout << "current id_name types are \n";
                for (const DataType &dt : elem.get_data_types())
                {
                    std::cout << dt << std::endl;
                }
                std::cout << "right side types are \n";
                for (const DataType &dt : right_side_types)
                {
                    std::cout << dt << std::endl;
                }
                elem.add_array_types(right_side_types);
                std::cout << "current id_name types are after \n";
                for (const DataType &dt : elem.get_data_types())
                {
                    std::cout << dt << std::endl;
                }
            }
            else
            {

                elem.add_data_types(right_side_types);
            }
        }
    }

    // std::cout << "inferred datatype of " << left_side->get_value() << " as " << right_side_type << std::endl;
    // // Update left side type in symbol table
    // this->current_symbol_table.get_symbol(left_side->get_value()).add_data_type(right_side_type);
}

bool SemanticActions::has_previous_sibling_of_lhs(const AST_Node *expression)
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

bool SemanticActions::is_static_typed(const AST_Node *leftside) const
{
    // Logic for checking if leftside of assignment is statically typed
    // TODO: add more
    bool is_var = this->is_variable(leftside);
    if (is_var && this->current_table()->variable_exists(leftside->get_value()))
    {
        // std::cout << "printing table" << std::endl;
        // this->current_table()->print();
        return this->current_table()->get_symbol(leftside->get_value()).is_static_typed();
    }

    return is_object_property(leftside) && !this->is_array_element(leftside);
}

void SemanticActions::ensure_only_in_function()
{
    if (this->current_table()->get_type() != SymbolTable::Type::LOCAL)
    {
        throw SemanticError("Return statement outside of function");
    }
}

bool SemanticActions::is_loop_block(const AST_Node *node) const
{

    const AST_Node *parent = node->get_parent();

    return parent && node->get_type() == Node::BLOCK && this->is_loop(parent);
}

void SemanticActions::semantic_function_def(const AST_Node *definition)
{
    // Logic for semantic function definition
    // We need to check:

    // if (definition->get_children_count() != 4)
    // {
    //     // Return is missing - error
    //     throw std::runtime_error("Non-constructor function must have a specified return type");
    // }

    const std::string &name = definition->get_leftmost_child()->get_value();
    // this->current_symbol_table = this->global_symbol_table.get_function_symbol_table(name);
    this->set_current_table(this->global_table().get_function_symbol_table(name));
    this->ensure_return_all_paths(definition);

    const AST_Node *functionBody = definition->get_rightmost_child();

    this->perform_semantic_action(functionBody);
    this->set_current_table(&this->global_table());
}

void SemanticActions::semantic_class_def(const AST_Node *class_def)
{

    const AST_Node *classBody = class_def->get_rightmost_child();
    const AST_Node *name = class_def->get_leftmost_child();
    ClassSymbolTable *class_table = this->global_table().get_class_symbol_table(name->get_value());

    this->set_backup_table(class_table);
    std::cout << "semantic class def called" << std::endl;
    class_table->print();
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

void SemanticActions::semantic_function_call(const AST_Node *call, FunctionSymbolTable *existing_function_table)
{

    // Does the function exist?
    // If ctor, look for class name and in that class look for __construct

    bool is_ctor = this->global_table().class_exists(call->get_value());

    std::string name = call->get_value();

    const SymtableElement *elem = nullptr;

    const FunctionSymbolTable *function_table = existing_function_table;

    if (function_table == nullptr)
    {

        if (is_ctor)
        {
            std::string ctor_name = this->get_ctor_name();
            // Look for __construct
            // If not found, throw error
            if (!this->global_table().class_exists(name))
            {
                throw NameError("Class " + name + " not found");
            }

            const ClassSymbolTable *class_table = this->global_table().get_class_symbol_table(name);

            // Function_exists checks only in the class, not in the parent classes - which is correct
            // Ctors are not inherited
            if (!class_table->function_exists(ctor_name))
            {
                throw NameError("Constructor not found in class " + name);
            }

            elem = &class_table->get_own_symbol(ctor_name);
            function_table = class_table->get_method_symbol_table(ctor_name);
        }
        else
        {
            if (!this->global_table().function_exists(name))
            {
                throw NameError("Function " + name + " not found");
            }

            elem = &this->global_table().get_symbol(name);
            function_table = this->global_table().get_function_symbol_table(name);
        }
    }
    else
    {
        elem = function_table->is_method()
                   ? &function_table->get_class()->get_symbol(name)
                   : &this->global_table().get_symbol(name);
    }

    // Check if the function is called with correct number of arguments
    FunctionSymbolData *data = static_cast<FunctionSymbolData *>(elem->symbol_type.data);
    std::cout << "function name is " << name << std::endl;
    // data->print();
    this->validate_function_call_args(call, data, function_table);

    // if (call->get_children_count() != data->get_parameters().size())
    // {
    //     throw std::runtime_error("Function " + function_table->get_function_fullname() + " called with incorrect number of arguments");
    // }

    // // TODO: Check parameters if the types are compatible
    // const std::vector<FunctionSymbolData::FunctionParameter> &parameters = data->get_parameters();

    // for (size_t i = 0; i < call->get_children_count(); i++)
    // {
    //     const AST_Node *arg = call->get_child(i);

    //     arg->print();
    //     std::cout << "arg get type " << static_cast<int>(arg->get_type()) << std::endl;

    //     const FunctionSymbolData::FunctionParameter &param = parameters[i];

    //     this->perform_semantic_action(arg);

    //     std::unordered_set<DataType> arg_types = this->infer_type(arg);

    //     std::unordered_set<DataType> param_types = function_table->get_symbol(param.name).get_data_types();

    //     std::unordered_set<DataType> compatible = this->determine_compatible_set(param_types, arg_types, "=", true);

    //     if (compatible.size() == 0)
    //     {
    //         std::stringstream ss;
    //         ss << "Parameter `" << param.name << "` in function " << function_table->get_function_fullname() << " was provided with incompatible type, expected: ";
    //         for (const DataType &dt : param_types)
    //         {
    //             ss << dt << " ";
    //         }

    //         throw std::runtime_error(ss.str());
    //     }
    // }
}

void SemanticActions::semantic_function_argument(const AST_Node *arg, const FunctionSymbolData::FunctionParameter &param, const FunctionSymbolTable *func_table)
{
    // Logic for semantic function argument
    // We need to check:
    // - Argument type
    // - Parameter type
    // - Compatibility

    std::cout << "arg to string" << arg->to_string() << std::endl;
    std::cout << "arg type is" << arg->type_to_string() << std::endl;

    if (!param.is_variadic)
        this->perform_semantic_action(arg);

    std::unordered_set<DataType> arg_types = this->infer_type(arg);

    for (const DataType &dt : arg_types)
    {
        std::cout << "\narg type: " << dt << std::endl;
    }

    // std::unordered_set<DataType> param_types = func_table->get_symbol(param.name).get_data_types();
    std::unordered_set<DataType> param_types = param.data_types;

    for (const DataType &dt : param_types)
    {
        std::cout << "\nparam type: " << dt << std::endl;
    }

    std::unordered_set<DataType> compatible = this->determine_compatible_set(param_types, arg_types, "param", true);

    for (const DataType &dt : compatible)
    {
        std::cout << "\ncompatible type: " << dt << std::endl;
    }

    if (compatible.size() == 0)
    {
        std::stringstream ss;
        std::string name = param.name.empty() ? "VARIADIC" : "`" + param.name + "`";
        ss << "Parameter " << name << " in function " << func_table->get_function_fullname() << " was provided with incompatible type, expected: ";
        for (const DataType &dt : param_types)
        {
            ss << dt << " ";
        }

        throw TypeError(ss.str());
    }
}

size_t SemanticActions::get_method_args_offset()
{
    return 0;
}

void SemanticActions::validate_function_call_args(const AST_Node *call, const FunctionSymbolData *func_data, const FunctionSymbolTable *func_table)
{
    size_t params_count = func_data->get_non_variadic_count();
    size_t args_count = call->get_children_count();
    bool has_variadic = func_data->has_variadic_params();

    size_t offset = func_table->is_method() ? this->get_method_args_offset() : 0;
    std::string subject = func_table->is_method() ? "Method" : "Function";
    size_t params_cnt_offseted = params_count - offset;

    if (!has_variadic)
    {
        if (args_count != params_cnt_offseted)
        {
            throw ArgumentError(subject + " " + func_table->get_function_fullname() + " called with incorrect number of arguments, expected: " +
                                std::to_string(params_cnt_offseted) + ", got: " + std::to_string(args_count));
        }
    }
    else
    {
        std::cout << "has variadic" << std::endl;
        if (args_count < params_cnt_offseted)
        {
            throw ArgumentError(subject + " " + func_table->get_function_fullname() + " called with incorrect number of arguments, expected atleast: " +
                                std::to_string(params_cnt_offseted) + ", got: " + std::to_string(args_count));
        }
    }

    const std::vector<FunctionSymbolData::FunctionParameter> &non_variadic_params = func_data->get_non_variadic_params();

    std::cout << "non variadic params count: " << non_variadic_params.size() << std::endl;

    std::cout << "func data is " << std::endl;
    std::cout << func_table->get_function_fullname() << std::endl;

    std::cout << "offset is " << offset << std::endl;
    // func_data->print();

    for (size_t i = offset; i < non_variadic_params.size(); i++)
    {
        const AST_Node *arg = call->get_child(i - offset);

        const FunctionSymbolData::FunctionParameter &param = non_variadic_params[i];

        this->semantic_function_argument(arg, param, func_table);
    }

    if (has_variadic)
    {

        const FunctionSymbolData::FunctionParameter &param = func_data->get_variadic_param();

        for (size_t i = params_count; i < call->get_children_count(); i++)
        {
            const AST_Node *arg = call->get_child(i);
            this->semantic_function_argument(arg, param, func_table);
        }
    }

    perform_function_call_transformation(call, func_table);
}

void SemanticActions::semantic_return(const AST_Node *return_stmt)
{

    // Check if return is in a function
    this->ensure_only_in_function();

    std::unordered_set<DataType> types;
    if (return_stmt->get_children_count() != 0)
    {
        // Return statement without any value
        this->perform_semantic_action(return_stmt->get_leftmost_child());
        types = this->infer_type(return_stmt->get_leftmost_child());
    }
    else
    {
        types = {DataType(DType::VOID)};
    }

    // Downcast is 100% safe here, since return is only allowed in functions
    FunctionSymbolTable *function_table = static_cast<FunctionSymbolTable *>(this->current_table());

    SymbolTable *lookup_table = &this->global_table();

    // are we within class context?
    if (function_table->is_method())
        lookup_table = this->backup_table();

    const std::string &function_name = function_table->get_function_name();
    // lookup_table->print();
    const SymtableElement &elem = lookup_table->get_symbol(function_name);

    const std::unordered_set<DataType> &return_types = elem.get_data_types();

    std::unordered_set<DataType> compatible = this->determine_compatible_set(return_types, types, "return", true);

    if (compatible.size() == 0)
    {
        throw TypeError("Type incompatibility detected in return statement " + return_stmt->to_string());
    }
}

void SemanticActions::perform_global_statement(const AST_Node *var)
{
    // Logic for global statement
    // We need to check:
    // 1. Add the variable to the global symbol table
    const std::string &id = var->get_value();

    if (!this->global_table().variable_exists(id))
    {
        throw NameError("Global variable " + id + " not defined");
    }
    SymtableElement &elem = this->global_table().get_symbol(id);

    // Downcast is 100% safe
    FunctionSymbolTable *function_table = static_cast<FunctionSymbolTable *>(this->current_table());

    function_table->add_reference(id, &elem);
}

void SemanticActions::semantic_global(const AST_Node *global_stmt)
{
    // Logic for semantic global
    // We need to check:
    // 1. Check if global statement is in a function
    // 2. Add the variable to the global symbol table

    this->ensure_only_in_function();

    global_stmt->foreach_child([this](const AST_Node *var)
                               { this->perform_global_statement(var); });
}

void SemanticActions::semantic_throw(const AST_Node *throw_stmt)
{
    const AST_Node *exception = throw_stmt->get_leftmost_child();

    this->perform_semantic_action(exception);

    std::unordered_set<DataType> exception_type = this->infer_type(exception);

    if (exception_type.size() != 1 || !(*exception_type.begin()).is_instance_of("Exception"))
    {
        throw TypeError("Only expressions of type `Exception` can be thrown, in " + exception->to_string());
    }
}

void SemanticActions::semantic_try_catch_finally(const AST_Node *try_catch_finally)
{
    const AST_Node *try_block = try_catch_finally->get_leftmost_child();

    this->perform_semantic_action(try_block);

    for (size_t i = 1; i < try_catch_finally->get_children_count(); i++)
    {
        const AST_Node *block = try_catch_finally->get_child(i);
        if (block->get_value() == "Catch")
        {
            const AST_Node *exception = block->get_leftmost_child();
            // const AST_Node *alias = exception->get_leftmost_child();

            DataType exception_type =
                *(DataType::from_string(exception->get_value(), Language::PHP).begin());

            if (!exception_type.is_instance_of("Exception"))
            {
                throw TypeError("Type compatible with `Exception` expected, got " + exception->get_value() + " in catch");
            }

            this->perform_semantic_action(block->get_rightmost_child());
        }
        else if (block->get_value() == "Finally")
        {
            this->perform_semantic_action(block->get_leftmost_child());
        }
    }
}

bool SemanticActions::semantic_condition(const AST_Node *condition)
{
    this->perform_semantic_action(condition); // Condition

    std::unordered_set<DataType> expression_types = this->infer_type(condition);
    std::unordered_set<DataType> compatible = this->determine_compatible_set({DataType(DType::BOOL)}, expression_types, "condition", true);

    return compatible.size() > 0;
}

void SemanticActions::semantic_if_statement(const AST_Node *if_stmt)
{

    const AST_Node *condition = if_stmt->get_leftmost_child();
    const AST_Node *block = if_stmt->get_child(1);

    if (!this->semantic_condition(condition))
    {
        throw TypeError("Type incompatibility detected in condition " + condition->to_string());
    }

    this->perform_semantic_action(block);

    if (if_stmt->get_children_count() < 3)
    {
        return;
    }

    for (size_t i = 2; i < if_stmt->get_children_count(); i++)
    {
        const AST_Node *else_block = if_stmt->get_child(i);
        if (this->is_else_statement(else_block))
        {
            this->perform_semantic_action(else_block->get_leftmost_child());
        }
        else
        {
            // its elseif
            this->semantic_if_statement(else_block);
        }
    }
}

// returns the set of datatypes the LAST object in the chain can have
// Ex: $this->a->b->c, returns possible datatypes of c
std::unordered_set<DataType> SemanticActions::validate_object_chain(const AST_Node *object_chain, ClassSymbolTable **last_class_table)
{
    // Current table contains either global or function symbol table
    // Backup class table contains class symbol table or nullptr (if outside class)

    // object_chain->print();

    const AST_Node *lead_obj = object_chain;
    std::unordered_set<DataType>
        lead_obj_types = {};

    bool previous_this = false;
    ClassSymbolTable *last_elem_class_table = nullptr;

    if (this->is_this(lead_obj))
    {
        if (this->backup_table() == nullptr)
        {
            throw SemanticError("Cannot use $this outside of class, used in " + object_chain->to_string());
        }

        lead_obj_types = {DataType(DType::CLASS_INSTANCE, this->backup_table()->get_class_name())};
        previous_this = true;
    }
    else
    {
        const SymtableElement &elem = this->current_table()->get_symbol(lead_obj->get_value());

        lead_obj_types = elem.get_data_types();
    }

    if (lead_obj_types.size() == 0)
    {
        throw TypeError("Object " + lead_obj->to_string() + " has no data types");
    }

    do
    {
        std::unordered_set<DataType> new_types = {};
        // Lead object types has maximum of 2 elements

        // std::cout << "checking data types of object " << lead_obj->get_value() << std::endl;

        if (lead_obj->get_rightmost_child()->get_type() != AST_Node::NodeType::IDENTIFIER &&
            lead_obj->get_rightmost_child()->get_type() != AST_Node::NodeType::FUNCTION_CALL &&
            lead_obj->get_rightmost_child()->get_type() != AST_Node::NodeType::ARRAY_ACCESS)
        {
            break;
        }

        bool no_class_instance = true;
        bool possibly_null = false;

        for (const DataType &dt : lead_obj_types)
        {
            if (dt.type_name == DType::ANY)
            {
                return {DataType(DType::ANY)};
            }
            if (!dt.is_class_instance())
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
                throw NameError("Class " + instance_of + " not found");
            }

            last_elem_class_table = class_table;

            const AST_Node *prop = lead_obj->get_rightmost_child();
            std::cout << "checking property " << prop->get_value() << std::endl;

            if (!class_table->member_exists(prop->get_value()))
            {
                throw NameError("Property " + prop->get_value() + " not found in class " + instance_of);
            }

            if (!class_table->member_accessible(prop->get_value(), previous_this))
            {
                throw EncapsulationError("Property " + prop->get_value() + " is not accessible");
            }

            if (prop->get_type() == AST_Node::NodeType::FUNCTION_CALL)
            {
                this->semantic_function_call(prop, class_table->get_method_symbol_table(prop->get_value()));
            }
            else if (prop->get_type() == AST_Node::NodeType::ARRAY_ACCESS)
            {
                std::unordered_set<DataType> t =
                    this->validate_array_access(prop, class_table);

                new_types.insert(t.begin(), t.end());
                continue;
            }

            const SymtableElement &elem = class_table->get_symbol(prop->get_value());

            new_types.insert(elem.get_data_types().begin(), elem.get_data_types().end());
        }

        lead_obj_types = new_types;

        if (no_class_instance)
        {
            throw TypeError("Object " + lead_obj->get_value() + " is NOT a class instance");
        }
        else if (possibly_null)
        {
            // Warning
            // std::cout << "Warning: Object " << lead_obj->to_string() << " is possibly null" << std::endl;
            WARN("Object " + lead_obj->get_value() + " is possibly null");
        }

        lead_obj = lead_obj->get_rightmost_child();

        previous_this = false;

    } while (lead_obj->get_children_count() > 0);

    // for (const DataType &dt : lead_obj_types)
    // {
    //     std::cout << "final types are " << dt << std::endl;
    // }
    if (last_class_table != nullptr)
    {
        *last_class_table = last_elem_class_table;
    }

    return lead_obj_types;
}

std::unordered_set<DataType> SemanticActions::validate_array_access(const AST_Node *array_access, const SymbolTable *lookin)
{

    const AST_Node *var = array_access;

    const SymbolTable *table = lookin == nullptr ? this->current_table() : lookin;

    std::unordered_set<DataType> var_types = table->get_symbol(var->get_value()).get_data_types();

    std::unordered_set<DataType> comp = this->determine_compatible_set(var_types, "[]");

    for (const DataType &dt : comp)
    {
        std::cout << "compatible type: " << dt << std::endl;
    }

    if (comp.size() == 0)
    {
        throw TypeError("Subscript operator not allowed on variable " + var->to_string());
    }

    for (size_t i = 0; i < array_access->get_children_count(); i++)
    {
        const AST_Node *array_idx = array_access->get_child(i);
        std::unordered_set<DataType> idx_types = this->infer_type(array_idx);

        for (const DataType &dt : var_types)
        {
            std::cout << "var type: " << dt << std::endl;
        }

        for (const DataType &dt : idx_types)
        {
            std::cout << "index type: " << dt << std::endl;
        }

        std::unordered_set<DataType> comp = this->determine_compatible_set(var_types, idx_types, "[]");

        if (comp.size() == 0)
        {
            throw ArgumentError("Bad array access");
        }

        var_types = comp;
    }

    return var_types;
}
