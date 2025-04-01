#include "semantics/PythonSemanticActions.hpp"

PythonSemanticActions::PythonSemanticActions()
{
    this->add_builtin_features();
}

bool PythonSemanticActions::is_void_return_type(const AST_Node *return_type) const
{
    // Python does not have explicit void return type
    return false;
}

bool PythonSemanticActions::is_operator_new(const std::string &op) const
{
    // Python does not have an operator new
    return false;
}

bool PythonSemanticActions::is_pure_assign_op(const std::string &op) const
{
    return op == "=" || op == ":=";
}

bool PythonSemanticActions::is_assign_op(const std::string &op) const
{
    return is_pure_assign_op(op) || op == "+=" || op == "-=" || op == "*=" || op == "/=" || op == "//=";
}

bool PythonSemanticActions::is_relational_op(const std::string &op) const
{
    return op == "==" || op == "!=" || op == "<" || op == "<=" || op == ">" || op == ">=";
}

bool PythonSemanticActions::is_logical_op(const std::string &op) const
{
    return op == "and" || op == "or" || op == "not";
}

bool PythonSemanticActions::is_arithmetic_op(const std::string &op) const
{
    return op == "+" || op == "-" || op == "*" || op == "/" || op == "//";
}

bool PythonSemanticActions::is_this(const AST_Node *expression) const
{
    return expression->get_type() == Node::VARIABLE && expression->get_value() == "self";
}

bool PythonSemanticActions::is_loop(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT &&
           (node->get_value() == "WhileStatement" || node->get_value() == "ForeachStatement");
}

void PythonSemanticActions::add_builtin_features()
{
    // Add built-in features for Python
    // For example, add built-in functions or classes
    // this->global_table().add_function("print", ...);
    // this->global_table().add_class("Exception", ...);
}

void PythonSemanticActions::semantic_ctor(const AST_Node *ctor)
{
    // extract ALl assign nodes "=" that have THREE immediate children
    // the LEFT SIDE MUST start with `self`

    std::vector<const AST_Node *> assign_nodes;
    std::function<void(const AST_Node *)> extract_class_members =
        [&extract_class_members, &assign_nodes](const AST_Node *node)
    {
        if (node->get_type() == Node::ASSIGN &&
            node->get_children_count() == 3)
        {
            const AST_Node *lhs = node->get_leftmost_child();
            if (lhs->get_type() == Node::VARIABLE && lhs->get_value() == "self" && lhs->get_children_count() == 1)
            {
                assign_nodes.push_back(node);
            }
        }
        for (const AST_Node *child : node->get_children())
        {
            extract_class_members(child);
        }
    };

    extract_class_members(ctor);

    for (const AST_Node *&node : assign_nodes)
    {

        const AST_Node *lhs = node->get_leftmost_child();
        const AST_Node *type = node->get_child(1);

        const std::string &var_name = lhs->get_leftmost_child()->get_value();

        std::unordered_set<DataType> data_types = DataType::from_string(type->get_value(), Language::PYTHON);

        member_name_to_access_specifier(var_name);

        this->backup_table()->add_class_variable(var_name, get_access_specifier(), data_types);
    }

    // this->backup_table()->print();

    // exit(1);
}

void PythonSemanticActions::semantic_method_def(const AST_Node *definition)
{
    // Logic for semantic method definition
    const std::string &name = definition->get_leftmost_child()->get_value();
    if (definition->get_children_count() == 4 && name == "__init__")
    {
        throw std::runtime_error("Constructor cannot have a return type");
    }

    this->ensure_return_all_paths(definition);

    if (name == get_ctor_name())
    {
        // extract all class member definitions
        // and add them to the class symbol table
        this->semantic_ctor(definition);
    }

    const AST_Node *methodBody = definition->get_rightmost_child();
    FunctionSymbolTable *method_table = this->backup_table()->get_method_symbol_table(name);

    this->set_current_table(method_table);

    // Check if it contains a `self` parameter at the first position
    const std::vector<FunctionSymbolData::FunctionParameter> &parameters = method_table->get_parameters();

    if (parameters.size() == 0 || parameters[0].name != "self")
    {
        throw std::runtime_error("Method " + method_table->get_function_fullname() + " must have a `self` parameter as the first argument");
    }

    this->perform_semantic_action(methodBody);
    this->set_current_table(&this->global_table());
}

void PythonSemanticActions::semantic_for_loop(const AST_Node *for_loop)
{
    // Logic for semantic for loop
    // We need to check:
    size_t n_children = for_loop->get_children_count();
    const AST_Node *key = n_children == 4 ? for_loop->get_leftmost_child() : nullptr;
    const AST_Node *value = n_children == 4 ? for_loop->get_child(1) : for_loop->get_leftmost_child();
    const AST_Node *array = n_children == 4 ? for_loop->get_child(2) : for_loop->get_child(1);
    const AST_Node *block = for_loop->get_rightmost_child();

    const AST_Node *array_last = array->get_furthest_right_child();

    bool is_dot_value = this->is_object_property(array) && array_last->get_type() == Node::FUNCTION_CALL && array_last->get_value() == "values";
    bool is_dot_items = this->is_object_property(array) && array_last->get_type() == Node::FUNCTION_CALL && array_last->get_value() == "items";
    bool is_enumerate = array->get_type() == Node::FUNCTION_CALL && array->get_value() == "enumerate";

    bool has_key = key != nullptr;

    std::cout << "is dot value: " << is_dot_value << std::endl;
    std::cout << "is dot items: " << is_dot_items << std::endl;

    if (has_key && !is_dot_items && !is_enumerate)
    {
        throw std::runtime_error("For...in loop with specified key must use .items() for dictionaries and enumerate() for lists");
    }
    else if (!has_key && (is_dot_items || is_enumerate))
    {
        throw std::runtime_error("For...in loop without specified key cannot use .items() or enumerate()");
    }
    else if (has_key && is_dot_value)
    {
        throw std::runtime_error("For...in loop with specified key cannot use .values()");
    }

    std::unordered_set<DataType> array_types;
    std::string op = "";

    if (is_dot_value || is_dot_items)
    {
        AST_Node array_without_dot = *array;

        delete array_without_dot.get_furthest_right_child();

        op = "dict_functions";
        array_types = this->infer_type(&array_without_dot);
    }
    else
    {
        array_types = this->infer_type(array);
        op = "[]";
    }

    std::unordered_set<DataType> compatible = this->determine_compatible_set(array_types, op);
    if (compatible.size() == 0)
    {
        std::string msg = (op == "[]") ? "Foreach argument must be an array or dictionary" : ".values() or .items() can only be used on a dictionary";

        throw std::runtime_error(msg);
    }
}

DataType::DataTypeEnum PythonSemanticActions::determine_type(DataType operand, const std::string &op) const
{
    // Logic for determining type based on operation
    // For example, if op is "+", return the type of the result

    if (op == "dict_functions")
    {
        if (operand.type_name != DType::DICTIONARY)
        {
            return DType::UNKNOWN;
        }

        return DType::DICTIONARY;
    }
    else if (op == "not")
    {
        return this->determine_type(operand, DataType(DType::BOOL), op);
    }
    else if (op == "+" || op == "-")
    {
        return this->determine_type(operand, DataType(DType::INT), op);
    }
    else if (op == "[]")
    {

        // This means indexing into some variable of DataType operand
        // We can only index into arrays or dictionaries
        if (operand.type_name == DType::ARRAY || operand.type_name == DType::DICTIONARY)
        {
            return operand.type_name;
        }
    }

    return DType::UNKNOWN;
}

DataType::DataTypeEnum PythonSemanticActions::determine_type(DataType left, DataType right, const std::string &op, bool strict_assign) const
{
    // Logic for determining type based on operation
    // For example, if op is "+", return the type of the result
    DType left_type = left.type_name;
    DType right_type = right.type_name;

    if (this->is_pure_assign_op(op))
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

        if (left_type == DType::BOOL && (right_type == DType::INT || right_type == DType::FLOAT))
        {
            return DType::BOOL;
        }

        return DType::UNKNOWN;
    }
    else if (is_assign_op(op))
    {
        // +=, -=, *=, /=, //=
        std::string o = op == "//=" ? "//" : op.substr(0, 1);
        DType d = this->determine_type(left, right, o);
        return d;
    }

    if (is_arithmetic_op(op))
    {
        bool left_side_numeric = left_type == DType::INT || left_type == DType::FLOAT;
        bool right_side_numeric = right_type == DType::INT || right_type == DType::FLOAT;

        if (left_side_numeric && right_side_numeric)
        {
            if (left_type == DType::INT && right_type == DType::INT)
            {
                if (op == "/")
                {
                    return DType::FLOAT; // Allow implicit promotion from INT to FLOAT
                }
                return DType::INT;
            }
            else if (left_type == DType::FLOAT || right_type == DType::FLOAT)
            {
                // return DType::FLOAT;
                if (op == "//")
                {
                    return DType::INT;
                }

                return DType::FLOAT;
            }
        }
        // todo: possibly list concatenation ?
        // todo: possibly string repetition ?

        return DType::UNKNOWN;
    }
    else if (is_relational_op(op))
    {
        // Compatibility:
        // INT op INT, INT op FLOAT, FLOAT op INT, FLOAT op FLOAT, STRING op STRING
        if ((left_type == DType::INT && right_type == DType::INT) ||
            (left_type == DType::INT && right_type == DType::FLOAT) ||
            (left_type == DType::FLOAT && right_type == DType::INT) ||
            (left_type == DType::FLOAT && right_type == DType::FLOAT) ||
            (left_type == DType::STRING && right_type == DType::STRING))
        {
            return DType::BOOL;
        }

        return DType::UNKNOWN;
    }
    else if (is_logical_op(op))
    {
        // // Only compatible with BOOL op BOOL
        // if (left_type != DType::BOOL || right_type != DType::BOOL)
        // {
        //     return DType::UNKNOWN;
        // }
        // INT and FLOAT can be implicitly converted to BOOL
        bool left_bool = left_type == DType::BOOL || left_type == DType::INT || left_type == DType::FLOAT;
        bool right_bool = right_type == DType::BOOL || right_type == DType::INT || right_type == DType::FLOAT;

        if (left_bool && right_bool)
        {
            return DType::BOOL;
        }

        return DType::UNKNOWN;
    }
    else if (op == "|" || op == "&")
    {
        if (left_type == DType::INT && right_type == DType::INT)
        {
            return DType::INT;
        }
    }
    else if (op == "concat")
    {
        if (left_type == DType::STRING && right_type == DType::STRING)
        {
            return DType::STRING;
        }
    }

    return DType::UNKNOWN;
}

std::string PythonSemanticActions::get_ctor_name() const
{
    return "__init__";
}

void PythonSemanticActions::validate_function_call_args(const AST_Node *call, const FunctionSymbolData *func_data, const FunctionSymbolTable *func_table)
{
    // In Python, methods have `self` as the first parameter
    // Which does not count towards the number of parameters
    bool is_method = func_table->is_method();

    if (!is_method)
    {
        // This case is the same as the base class
        return SemanticActions::validate_function_call_args(call, func_data, func_table);
    }

    size_t params_count = func_data->get_parameters().size();
    size_t args_count = call->get_children_count();
    // Check if the function is called with correct number of arguments
    // -1 for `self`
    if (args_count != params_count - 1)
    {
        throw std::runtime_error("Method " + func_table->get_function_fullname() + " called with incorrect number of arguments, expected : " +
                                 std::to_string(params_count - 1) + ", got: " + std::to_string(args_count));
    }

    for (size_t i = 1; i < call->get_children_count(); i++)
    {
        const AST_Node *arg = call->get_child(i);

        const FunctionSymbolData::FunctionParameter &param = func_data->get_parameters()[i - 1];
        this->semantic_function_argument(arg, param, func_table);
    }
}

void PythonSemanticActions::perform_semantic_action(const AST_Node *const &determinant)
{

    if (determinant == nullptr)
    {
        return;
    }

    const AST_Node *const &ast = determinant;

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
    case Node::CLASSDEF:
    {
        this->semantic_class_def(ast);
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
    case Node::FUNCTION_CALL:
    {
        this->semantic_function_call(ast);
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
        else if (val == "Throw")
        {
            this->semantic_throw(ast);
        }
        else if (val == "IfStatement")
        {
            this->semantic_if_statement(ast);
        }
        else if (val == "break" || val == "continue")
        {
            if (!this->is_inside_loop(ast))
            {
                throw std::runtime_error("Detected " + val + " statement outside of loop");
            }
        }
        else if (val == "TryCatchFinallyStatement")
        {
            this->semantic_try_catch_finally(ast);
        }
        else if (val == "ForeachStatement")
        {
            this->semantic_for_loop(ast);
        }

        break;
    }
    }
}
