#include "semantics/PHPSemanticActions.hpp"
#include <vector>
#include <functional>
#include <sstream>
#include "utils/Utility.hpp"

PHPSemanticActions::PHPSemanticActions()
{
    this->add_builtin_features();
}

void PHPSemanticActions::perform_function_call_transformation(const AST_Node *call, const FunctionSymbolTable *func_table)
{
    // Suppress unused variable warning
    UNUSED(call);
    UNUSED(func_table);
    // No-op
}

void PHPSemanticActions::add_builtin_features()
{

    GlobalSymbolTable &global_table = this->global_table();
    using Param = FunctionSymbolData::FunctionParameter;

    // Math functions
    Param mandatory1("a", {DataType(DType::INT), DataType(DType::FLOAT)});
    Param mandatory2("b", {DataType(DType::INT), DataType(DType::FLOAT)});
    Param optional("", {DataType(DType::INT), DataType(DType::FLOAT)}, true);

    global_table.add_function("min", {mandatory1, mandatory2, optional}, {DataType(DType::INT), DataType(DType::FLOAT)});

    global_table.add_function("max", {mandatory1, mandatory2, optional}, {DataType(DType::INT), DataType(DType::FLOAT)});

    // Intdiv
    // FunctionSymbolTable *intdiv_table = new FunctionSymbolTable("intdiv");
    Param p1("dividend", {DataType(DType::INT)});
    Param p2("divisor", {DataType(DType::INT)});

    global_table.add_function("intdiv", {p1, p2}, DataType(DType::INT));

    // Abs
    // FunctionSymbolTable *abs_table = new FunctionSymbolTable("abs");
    Param p3("number", {DataType(DType::INT), DataType(DType::FLOAT)});
    global_table.add_function("abs", {p3}, DataType(DType::INT));

    // String functions
    // Strlen
    // FunctionSymbolTable *strlen_table = new FunctionSymbolTable("strlen");
    Param p4("string", {DataType(DType::STRING)});
    global_table.add_function("strlen", {p4}, DataType(DType::INT));

    // Explode
    // FunctionSymbolTable *explode_table = new FunctionSymbolTable("explode");
    // Param p5("delimiter", {DataType(DType::STRING)});
    // Param p6("string", {DataType(DType::STRING)});
    // Param p7("limit", {DataType(DType::INT)});
    // global_table.add_function("explode", explode_table, {p5, p6, p7}, DataType(DType::ARRAY));

    // // Implode
    // FunctionSymbolTable *implode_table = new FunctionSymbolTable("implode");
    // Param p8("glue", {DataType(DType::STRING)});
    // Param p9("pieces", {DataType(DType::ARRAY)});
    // global_table.add_function("implode", implode_table, {p8, p9}, DataType(DType::STRING));

    // Array functions
    // Count
    // FunctionSymbolTable *count_table = new FunctionSymbolTable("count");
    Param p10("array", {DataType(DType::ARRAY)});
    global_table.add_function("count", {p10}, DataType(DType::INT));

    // Todo: array_push, array_merge

    // Type functions
    // intval
    // FunctionSymbolTable *intval_table = new FunctionSymbolTable("intval");
    Param p11("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("intval", {p11}, DataType(DType::INT));

    // floatval
    // FunctionSymbolTable *floatval_table = new FunctionSymbolTable("floatval");
    Param p12("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("floatval", {p12}, DataType(DType::FLOAT));

    // strval
    // FunctionSymbolTable *strval_table = new FunctionSymbolTable("strval");
    Param p13("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("strval", {p13}, DataType(DType::STRING));

    // boolval
    // FunctionSymbolTable *boolval_table = new FunctionSymbolTable("boolval");
    Param p14("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("boolval", {p14}, DataType(DType::BOOL));

    // Utility
    // exit
    // FunctionSymbolTable *exit_table = new FunctionSymbolTable("exit");
    // Param p15("status", {DataType(DType::INT), DataType(DType::STRING)});
    // global_table.add_function("exit", exit_table, {p15}, DataType(DType::VOID));

    // gettype
    // FunctionSymbolTable *gettype_table = new FunctionSymbolTable("gettype");
    Param p16("var", DataType::datatype_any());
    global_table.add_function("gettype", {p16}, DataType(DType::STRING));

    // Exception class
    ClassSymbolTable *exception_table = new ClassSymbolTable("Exception");
    exception_table->add_class_variable("message", AccessSpecifier::PROTECTED, {DataType(DType::STRING)});
    // FunctionSymbolTable *get_msg = new FunctionSymbolTable("getMessage", exception_table);
    // exception_table->add_method("getMessage", AccessSpecifier::PUBLIC, get_msg, DataType(DType::STRING));

    Param exception_msg("message", {DataType(DType::STRING)});
    FunctionSymbolTable *ctor = new FunctionSymbolTable("__construct", exception_table);
    exception_table->add_method("__construct", AccessSpecifier::PUBLIC, ctor, {exception_msg}, DataType(DType::VOID));

    global_table.add_class("Exception", exception_table);
}

bool PHPSemanticActions::is_loop(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT &&
           (node->get_value() == "WhileStatement" ||
            node->get_value() == "ForStatement" || node->get_value() == "ForeachStatement");
}

bool PHPSemanticActions::is_void_return_type(const AST_Node *return_type) const
{
    return return_type->get_value() == "void";
}

void PHPSemanticActions::semantic_method_def(const AST_Node *definition)
{
    // Logic for semantic method definition
    // We need to check:
    const std::string &name = definition->get_leftmost_child()->get_value();

    // if (definition->get_children_count() != 4)
    // {
    //     if (name != "__construct")
    //     {
    //         throw std::runtime_error("Non-constructor method must have a specified return type");
    //     }
    // }
    // else
    if (definition->get_children_count() == 4 && name == "__construct")
    {
        throw SemanticError("Constructor cannot have a return type");
    }

    // this->current_symbol_table = this->global_symbol_table.get_function_symbol_table(name);
    this->set_current_table(this->backup_table()->get_method_symbol_table(name));
    this->ensure_return_all_paths(definition);

    const AST_Node *methodBody = definition->get_rightmost_child();
    this->perform_semantic_action(methodBody);
    this->set_current_table(&this->global_table());
}

bool PHPSemanticActions::is_operator_new(const std::string &op) const
{
    return op == "new";
}

bool PHPSemanticActions::is_pure_assign_op(const std::string &op) const
{
    return op == "=";
}

bool PHPSemanticActions::is_assign_op(const std::string &op) const
{
    // Logic for checking if operator is an assignment operator
    return is_pure_assign_op(op) || op == "+=" || op == "-=" || op == "*=" || op == "/=";
}

bool PHPSemanticActions::is_relational_op(const std::string &op) const
{
    // Logic for checking if operator is a relational operator
    return op == "==" || op == "!=" || op == "<" || op == ">" || op == "<=" || op == ">=" || op == "===" || op == "!==";
}

bool PHPSemanticActions::is_logical_op(const std::string &op) const
{
    // Logic for checking if operator is a logical operator
    return op == "&&" || op == "||" || op == "!";
}

bool PHPSemanticActions::is_arithmetic_op(const std::string &op) const
{
    // Logic for checking if operator is an arithmetic operator
    return op == "+" || op == "-" || op == "*" || op == "/";
}

DataType::DataTypeEnum PHPSemanticActions::determine_type(const DataType &left, const DataType &right, const std::string &op, bool strict_assign) const
{
    // Logic for determining type of binary operation
    // We need to check:
    // 1. Determine type of left and right operands
    // 2. Determine type of operation
    // 3. Return the result type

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
            // This is assignment without any type checking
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

        if (left.is_array() || left.is_dict())
        {
            // Array and dict are compatible with each other
            // Because php has only one type of array
            if (right.is_array() || right.is_dict())
            {
                return left.type_name;
            }
        }

        return DType::UNKNOWN;
    }
    else if (is_assign_op(op))
    {
        // +=, -=, *=, /=
        DType d = this->determine_type(left, right, op.substr(0, 1));
        if (d == DType::UNKNOWN)
        {
            return DType::UNKNOWN;
        }

        return left.type_name;
    }

    if (is_arithmetic_op(op))
    {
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
                return DType::FLOAT;
            }
        }

        return DType::UNKNOWN;
    }
    else if (is_relational_op(op))
    {
        if (op == "<" || op == ">" || op == "<=" || op == ">=" || op == "==" || op == "!=")
        {
            // Compatibility:
            // INT op INT, INT op FLOAT, FLOAT op INT, FLOAT op FLOAT, STRING op STRING
            if ((left.is_int() && right.is_int()) ||
                (left.is_int() && right.is_float()) ||
                (left.is_float() && right.is_int()) ||
                (left.is_float() && right.is_float()) ||
                (left.is_string() && right.is_string())
            )
            {
                return DType::BOOL;
            }
        }
        else
        {
            // ===, !==
            // No custom type checking, since PHP's interpreter will handle it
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
    else if (op == ".")
    {
        // Compatibility:
        // STRING . STRING

        if (left.is_string() && right.is_string())
        {
            return DType::STRING;
        }
    }
    else if (op == "|" || op == "&")
    {
        if (left.is_numeric() &&
            right.is_int())
        {
            return DType::INT;
        }
    }

    return DType::UNKNOWN;
}

DataType::DataTypeEnum PHPSemanticActions::determine_type(const DataType &operand, const std::string &op) const
{
    // Logic for determining type of unary operation
    // We need to check:
    // 1. Determine type of operand
    // 2. Determine type of operation
    // 3. Return the result type
    if (operand.type_name == DType::ANY)
    {
        return DType::ANY;
    }

    if (op == "!")
    {
        return this->determine_type(operand, DataType(DType::BOOL), op);
    }
    else if (op == "++" || op == "--")
    {
        return this->determine_type(operand, DataType(DType::INT), op.substr(0, 1));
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
    else if (op == "echo")
    {

        if (operand.type_name == DType::STRING ||
            operand.type_name == DType::INT || operand.type_name == DType::FLOAT ||
            operand.type_name == DType::BOOL || operand.type_name == DType::NIL)
        {
            return DType::VOID;
        }
    }

    return DType::UNKNOWN;
}

bool PHPSemanticActions::is_this(const AST_Node *expression) const
{
    // Logic for checking if expression is 'this'
    return expression != nullptr && expression->get_type() == Node::VARIABLE && expression->get_value() == "this";
}

std::string PHPSemanticActions::get_ctor_name() const
{
    // In PHP, the constructor name is always __construct
    return "__construct";
}

void PHPSemanticActions::semantic_for_loop(const AST_Node *for_loop)
{

    const AST_Node *init = for_loop->get_leftmost_child();
    const AST_Node *condition = for_loop->get_child(1);
    const AST_Node *increment = for_loop->get_child(2);
    const AST_Node *block = for_loop->get_child(3);

    bool has_condition = condition->get_children_count() > 0;

    this->perform_semantic_action(init);
    if (has_condition && !this->semantic_condition(condition))
    {
        throw TypeError("Type incompatibility detected in condition");
    }

    this->perform_semantic_action(block);
    this->perform_semantic_action(increment);
}

void PHPSemanticActions::semantic_foreach_loop(const AST_Node *foreach_loop)
{
    // Logic for semantic foreach loop
    // We need to check:
    // 1. Check if the variable exists
    // 2. Check if the variable is an array
    // 3. Check if the key variable exists
    // 4. Check if the key variable is an integer
    // 5. Check if the value variable exists
    // 6. Check if the value variable is of the same type as the array elements

    const AST_Node *array = foreach_loop->get_leftmost_child();
    // const AST_Node *key = foreach_loop->get_children_count() == 4 ? foreach_loop->get_child(1) : nullptr;
    // const AST_Node *value = foreach_loop->get_child(foreach_loop->get_children_count() / 2);
    const AST_Node *block = foreach_loop->get_rightmost_child();

    this->perform_semantic_action(array);

    std::unordered_set<DataType> array_types = this->infer_type(array);

    if (array_types.find(DataType(DType::DICTIONARY)) != array_types.end())
    {
        array->set_meta_value("dict");
    }
    else if (array_types.find(DataType(DType::ARRAY)) != array_types.end())
    {
        array->set_meta_value("array");
    }

    std::unordered_set<DataType> compatible =
        this->determine_compatible_set(array_types, "[]");

    if (compatible.size() == 0)
    {
        throw TypeError("Foreach argument must be an array");
    }

    this->perform_semantic_action(block);
}

void PHPSemanticActions::semantic_echo(const AST_Node *echo_stmt)
{

    for (size_t i = 0; i < echo_stmt->get_children_count(); i++)
    {
        const AST_Node *arg = echo_stmt->get_child(i);

        this->perform_semantic_action(arg);

        std::unordered_set<DataType> arg_types = this->infer_type(arg);

        std::unordered_set<DataType> compatible = this->determine_compatible_set(arg_types, "echo");

        if (compatible.size() == 0)
        {
            throw TypeError("Argument #" + std::to_string(i + 1) + " in echo is of incompatible type");
        }
    }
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
    case Node::ARRAY_ACCESS:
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
        if (ast->get_value() == "new")
        {
            this->perform_semantic_action(ast->get_child(0));
        }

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
        else if (val == "WhileStatement")
        {
            if (!this->semantic_condition(ast->get_child(0)))
            {
                throw TypeError("Type incompatibility detected in condition");
            }

            this->perform_semantic_action(ast->get_child(1)); // Block
        }
        else if (val == "TryCatchFinallyStatement")
        {
            this->semantic_try_catch_finally(ast);
        }
        else if (val == "Throw")
        {
            this->semantic_throw(ast);
        }
        else if (val == "IfStatement")
        {
            this->semantic_if_statement(ast);
        }
        else if (val == "ForStatement")
        {
            this->semantic_for_loop(ast);
        }
        else if (val == "ForeachStatement")
        {
            this->semantic_foreach_loop(ast);
        }
        else if (val == "break" || val == "continue")
        {
            if (!this->is_inside_loop(ast))
            {
                throw SyntaxError("Detected " + val + " statement outside of loop");
            }
        }
        else if (val == "echo")
        {
            this->semantic_echo(ast);
        }

        break;
    }
    case Node::CLASSDEF:
    {
        this->semantic_class_def(ast);
        break;
    }
    case Node::FUNCTION_CALL:
    {
        this->semantic_function_call(ast);
        break;
    }

    default:
        break;
    }
}
