/**
 * @file PythonSemanticActions.cpp
 * @brief Implementation file for the PythonSemanticActions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#include "semantics/PythonSemanticActions.hpp"
#include "utils/Utility.hpp"

PythonSemanticActions::PythonSemanticActions()
{
    this->add_builtin_features();
}

void PythonSemanticActions::perform_function_call_transformation(const AST_Node *call, const FunctionSymbolTable *func_table)
{

    if (func_table->get_function_fullname() == "len")
    {
        // Based on the parameter, we need to change the function name in the AST
        // If it is a string, we need to change it to str_len
        const AST_Node *arg = call->get_child(0);
        std::unordered_set<DataType> arg_types = this->infer_type(arg);
        if (arg_types.find(DataType(DType::STRING)) != arg_types.end())
        {
            call->set_meta_value("str_len");
        }
    }
}

void PythonSemanticActions::language_specific_function_call_check(const AST_Node *call) const
{
    // No-op for Python
    UNUSED(call);
}

void PythonSemanticActions::language_specific_unary_op_handler(const AST_Node *unary_op)
{
    // No-op for Python
    UNUSED(unary_op);
}

void PythonSemanticActions::language_specific_statement_handler(const AST_Node *statement)
{
    const std::string &val = statement->get_value();

    if (val == "ForeachStatement")
    {
        this->semantic_for_loop(statement);
    }
}

bool PythonSemanticActions::is_void_return_type(const AST_Node *return_type) const
{
    // Python does not have explicit void return type
    UNUSED(return_type);
    return false;
}

bool PythonSemanticActions::is_operator_new(const std::string &op) const
{
    // Python does not have an operator new
    UNUSED(op);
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

bool PythonSemanticActions::is_division_op(const std::string &op) const
{
    return op == "/" || op == "//";
}

void PythonSemanticActions::add_builtin_features()
{
    // Add built-in features for Python
    // For example, add built-in functions or classes
    GlobalSymbolTable &global_table = this->global_table();
    using Param = FunctionSymbolData::FunctionParameter;

    // Math

    // Min, max
    Param mandatory1("a", {DataType(DType::INT), DataType(DType::FLOAT)});
    Param mandatory2("b", {DataType(DType::INT), DataType(DType::FLOAT)});
    Param optional("", {DataType(DType::INT), DataType(DType::FLOAT)}, true);

    global_table.add_function("min", {mandatory1, mandatory2, optional}, {DataType(DType::INT), DataType(DType::FLOAT)});

    global_table.add_function("max", {mandatory1, mandatory2, optional}, {DataType(DType::INT), DataType(DType::FLOAT)});

    // Abs
    // FunctionSymbolTable *abs_table = new FunctionSymbolTable("abs");
    Param p3("number", {DataType(DType::INT), DataType(DType::FLOAT)});
    global_table.add_function("abs", {p3}, DataType(DType::INT));

    // Type functions
    // int
    // FunctionSymbolTable *intval_table = new FunctionSymbolTable("int");
    Param p11("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("int", {p11}, DataType(DType::INT));

    // float
    // FunctionSymbolTable *floatval_table = new FunctionSymbolTable("float");
    Param p12("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("float", {p12}, DataType(DType::FLOAT));

    // str
    // FunctionSymbolTable *strval_table = new FunctionSymbolTable("str");
    Param p13("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("str", {p13}, DataType(DType::STRING));

    // bool
    // FunctionSymbolTable *boolval_table = new FunctionSymbolTable("bool");
    Param p14("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("bool", {p14}, DataType(DType::BOOL));

    // Utility
    // print
    Param print_varidic("", {DataType(DType::STRING), DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::BOOL), DataType(DType::NIL)}, true);
    global_table.add_function("print", {print_varidic}, DataType(DType::VOID));

    // len
    // FunctionSymbolTable *len_table = new FunctionSymbolTable("len");
    Param p15("obj", {DataType(DType::STRING), DataType(DType::ARRAY), DataType(DType::DICTIONARY)});
    global_table.add_function("len", {p15}, DataType(DType::INT));

    // type
    // FunctionSymbolTable *type_table = new FunctionSymbolTable("type");
    Param p16("var", DataType::datatype_any());
    global_table.add_function("type", {p16}, DataType(DType::STRING));

    // Exception class
    ClassSymbolTable *exception_table = new ClassSymbolTable("Exception");
    exception_table->add_class_variable("_message", AccessSpecifier::PROTECTED, {DataType(DType::STRING)});
    // FunctionSymbolTable *get_msg = new FunctionSymbolTable("getMessage", exception_table);
    // exception_table->add_method("getMessage", AccessSpecifier::PUBLIC, get_msg, DataType(DType::STRING));

    Param exception_msg("message", {DataType(DType::STRING)});
    FunctionSymbolTable *ctor = new FunctionSymbolTable("__init__", exception_table);
    exception_table->add_method("__init__", AccessSpecifier::PUBLIC, ctor, {exception_msg}, DataType(DType::VOID));

    global_table.add_class("Exception", exception_table);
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

    this->backup_table()->print();
    for (const AST_Node *&node : assign_nodes)
    {

        node->print();

        const AST_Node *lhs = node->get_leftmost_child();
        const AST_Node *type = node->get_child(1);

        const std::string &var_name = lhs->get_leftmost_child()->get_value();

        std::unordered_set<DataType> data_types = DataType::from_string(type->get_value(), Language::PYTHON);

        member_name_to_access_specifier(var_name);

        this->backup_table()->add_class_variable(var_name, get_access_specifier(), data_types);
    }

    this->backup_table()->print();

    // this->backup_table()->print();

    // exit(1);
}

void PythonSemanticActions::semantic_method_def(const AST_Node *definition)
{
    // Logic for semantic method definition
    const std::string &name = definition->get_leftmost_child()->get_value();
    bool ctor = name == get_ctor_name();
    if (definition->get_children_count() == 4 && ctor)
    {
        throw SemanticError("Constructor cannot have a return type");
    }
    this->backup_table()->print();

    if (ctor)
    {
        // extract all class member definitions
        // and add them to the class symbol table
        this->semantic_ctor(definition);
    }

    const AST_Node *methodBody = definition->get_rightmost_child();
    FunctionSymbolTable *method_table = this->backup_table()->get_method_symbol_table(name);

    this->set_current_table(method_table);
    this->ensure_return_all_paths(definition);

    // Check if it contains a `self` parameter at the first position
    const std::vector<FunctionSymbolData::FunctionParameter> &parameters = method_table->get_parameters();

    if (parameters.size() == 0 || parameters[0].name != "self")
    {
        throw SemanticError("Method " + method_table->get_function_fullname() + " must have a `self` parameter as the first argument");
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
    // const AST_Node *value = n_children == 4 ? for_loop->get_child(1) : for_loop->get_leftmost_child();
    const AST_Node *array = n_children == 4 ? for_loop->get_child(2) : for_loop->get_child(1);
    const AST_Node *block = for_loop->get_rightmost_child();

    const AST_Node *array_last = array->get_furthest_right_child();

    array->print();

    bool is_dot_value = this->is_object_property(array) && array_last->get_type() == Node::FUNCTION_CALL && array_last->get_value() == "values";
    bool is_dot_items = this->is_object_property(array) && array_last->get_type() == Node::FUNCTION_CALL && array_last->get_value() == "items";
    bool is_enumerate = array->get_type() == Node::FUNCTION_CALL && array->get_value() == "enumerate";

    bool has_key = key != nullptr;

    if (has_key && !is_dot_items && !is_enumerate)
    {
        throw ValueError("For...in loop with specified key must use .items() for dictionaries and enumerate() for lists");
    }
    else if (!has_key && (is_dot_items || is_enumerate))
    {
        throw ValueError("For...in loop without specified key cannot use .items() or enumerate()");
    }
    else if (has_key && is_dot_value)
    {
        throw ValueError("For...in loop with specified key cannot use .values()");
    }

    std::unordered_set<DataType> array_types;
    std::string op = "";

    if (is_dot_value || is_dot_items)
    {
        AST_Node array_without_dot = *array;

        // delete array_without_dot.get_furthest_right_child();
        array_without_dot.print();
        array_without_dot.get_furthest_right_child()->remove_self_from_parent();
        array_without_dot.print();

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

        throw TypeError(msg);
    }

    block->print();
    GlobalSymbolTable::get_instance().print();
    this->perform_semantic_action(block);
}

DataType::DataTypeEnum PythonSemanticActions::determine_type(const DataType &operand, const std::string &op) const
{
    // Logic for determining type based on operation
    // For example, if op is "+", return the type of the result

    if (operand.type_name == DType::ANY)
    {
        return DType::ANY;
    }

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
        if (operand.is_array() || operand.is_dict())
        {
            return operand.type_name;
        }
    }

    return DType::UNKNOWN;
}

DataType::DataTypeEnum PythonSemanticActions::determine_type(const DataType &left, const DataType &right, const std::string &op, bool strict_assign) const
{
    // Logic for determining type based on operation
    // For example, if op is "+", return the type of the result
    // DType left_type = left.type_name;
    // DType right_type = right.type_name;

    if (strict_assign)
    {
        if (left.type_name == DType::ANY)
        {
            return right.type_name;
        }
        else if (right.type_name == DType::ANY)
        {
            return left.type_name;
        }
    }
    else
    {
        if (left.type_name == DType::ANY || right.type_name == DType::ANY)
        {
            return DType::ANY;
        }
    }

    if (this->is_pure_assign_op(op))
    {
        if (!strict_assign)
        {
            return right.type_name;
        }

        if (left.is_class_instance() && right.is_class_instance())
        {
            // Check and potential polymorphism
            if (right.is_polymorphic_assignable(left))
            {
                return left.type_name;
            }

            return DType::UNKNOWN;
        }

        if (left == right)
        {
            return left.type_name;
        }

        if (left.is_float() && right.is_int())
        {
            return DType::FLOAT; // Allow implicit promotion from INT to FLOAT
        }

        if (left.is_bool() && right.is_truthy())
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
        if (d == DType::UNKNOWN)
        {
            return DType::UNKNOWN;
        }

        return left.type_name;
    }

    if (is_arithmetic_op(op))
    {
        // bool left_side_numeric = left_type == DType::INT || left_type == DType::FLOAT;
        // bool right_side_numeric = right_type == DType::INT || right_type == DType::FLOAT;
        bool left_side_numeric = left.is_numeric();
        bool right_side_numeric = right.is_numeric();

        if (left_side_numeric && right_side_numeric)
        {
            if (left.is_int() && right.is_int())
            {
                if (op == "/")
                {
                    return DType::FLOAT; // Allow implicit promotion from INT to FLOAT
                }
                return DType::INT;
            }
            else if (left.is_float() || right.is_float())
            {
                // return DType::FLOAT;
                if (op == "//")
                {
                    return DType::INT;
                }

                return DType::FLOAT;
            }
        }

        if (left.is_string() && right.is_string())
        {
            if (op == "+")
            {
                return DType::STRING;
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
        if ((left.is_int() && right.is_int()) ||
            (left.is_int() && right.is_float()) ||
            (left.is_float() && right.is_int()) ||
            (left.is_float() && right.is_float()) ||
            (left.is_string() && right.is_string()))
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

        bool left_bool = left.is_truthy();
        bool right_bool = right.is_truthy();

        if (left_bool && right_bool)
        {
            return DType::BOOL;
        }

        return DType::UNKNOWN;
    }
    else if (op == "|" || op == "&")
    {
        if (left.is_numeric() &&
            right.is_int())
        {
            return DType::INT;
        }
    }
    // else if (op == "concat")
    // {
    //     if (left_type == DType::STRING && right_type == DType::STRING)
    //     {
    //         return DType::STRING;
    //     }
    // }

    return DType::UNKNOWN;
}

std::string PythonSemanticActions::get_ctor_name() const
{
    return "__init__";
}

size_t PythonSemanticActions::get_method_args_offset()
{
    // Because of Python's `self` parameters
    return 1;
}

// void PythonSemanticActions::perform_semantic_action(const AST_Node *const &determinant)
// {

//     if (determinant == nullptr)
//     {
//         return;
//     }

//     const AST_Node *const &ast = determinant;

//     Node type = ast->get_type();

//     switch (type)
//     {
//     case Node::ASSIGN:
//     {
//         this->semantic_assign(ast);
//         break;
//     }
//     case Node::VARIABLE:
//     case Node::ARRAY_ACCESS:
//     {
//         this->infer_type(ast);
//         break;
//     }
//     case Node::EXPRESSION:
//     {
//         this->variables_exist(ast);
//         break;
//     }
//     case Node::BIN_OP:
//     case Node::UN_OP:
//     {
//         this->infer_type(ast);
//         break;
//     }
//     case Node::FUNCTION:
//     {
//         this->semantic_function_def(ast);
//         break;
//     }
//     case Node::METHOD:
//     {
//         this->semantic_method_def(ast);
//         break;
//     }
//     case Node::CLASSDEF:
//     {
//         this->semantic_class_def(ast);
//         break;
//     }
//     case Node::BLOCK:
//     {
//         for (size_t i = 0; i < ast->get_children_count(); i++)
//         {
//             this->perform_semantic_action(ast->get_child(i));
//         }
//         break;
//     }
//     case Node::FUNCTION_CALL:
//     {
//         this->semantic_function_call(ast);
//         break;
//     }
//     case Node::STATEMENT:
//     {
//         const std::string &val = ast->get_value();
//         if (val == "return")
//         {
//             this->semantic_return(ast);
//         }
//         else if (val == "global")
//         {
//             this->semantic_global(ast);
//         }
//         else if (val == "Throw")
//         {
//             this->semantic_throw(ast);
//         }
//         else if (val == "IfStatement")
//         {
//             this->semantic_if_statement(ast);
//         }
//         else if (val == "break" || val == "continue")
//         {
//             if (!this->is_inside_loop(ast))
//             {
//                 throw SyntaxError("Detected " + val + " statement outside of loop");
//             }
//         }
//         else if (val == "TryCatchFinallyStatement")
//         {
//             this->semantic_try_catch_finally(ast);
//         }
//         else if (val == "ForeachStatement")
//         {
//             this->semantic_for_loop(ast);
//         }

//         break;
//     }
//     default:
//         break;
//     }
// }
