#include "semantics/PHPSemanticActions.hpp"
#include <vector>
#include <functional>
#include <sstream>

PHPSemanticActions::PHPSemanticActions()
{
    this->add_builtin_features();
}

void PHPSemanticActions::add_builtin_features()
{

    GlobalSymbolTable &global_table = this->global_table();
    using Param = FunctionSymbolData::FunctionParameter;

    // Math functions
    // Min, max -- todo: variable number of arguments

    // Intdiv
    FunctionSymbolTable *intdiv_table = new FunctionSymbolTable("intdiv");
    Param p1("dividend", {DataType(DType::INT)});
    Param p2("divisor", {DataType(DType::INT)});

    global_table.add_function("intdiv", intdiv_table, {p1, p2}, DataType(DType::INT));

    // Abs
    FunctionSymbolTable *abs_table = new FunctionSymbolTable("abs");
    Param p3("number", {DataType(DType::INT), DataType(DType::FLOAT)});
    global_table.add_function("abs", abs_table, {p3}, DataType(DType::INT));

    // String functions
    // Strlen
    FunctionSymbolTable *strlen_table = new FunctionSymbolTable("strlen");
    Param p4("string", {DataType(DType::STRING)});
    global_table.add_function("strlen", strlen_table, {p4}, DataType(DType::INT));

    // Explode
    FunctionSymbolTable *explode_table = new FunctionSymbolTable("explode");
    Param p5("delimiter", {DataType(DType::STRING)});
    Param p6("string", {DataType(DType::STRING)});
    Param p7("limit", {DataType(DType::INT)});
    global_table.add_function("explode", explode_table, {p5, p6, p7}, DataType(DType::ARRAY));

    // Implode
    FunctionSymbolTable *implode_table = new FunctionSymbolTable("implode");
    Param p8("glue", {DataType(DType::STRING)});
    Param p9("pieces", {DataType(DType::ARRAY)});
    global_table.add_function("implode", implode_table, {p8, p9}, DataType(DType::STRING));

    // Array functions
    // Count
    FunctionSymbolTable *count_table = new FunctionSymbolTable("count");
    Param p10("array", {DataType(DType::ARRAY)});
    global_table.add_function("count", count_table, {p10}, DataType(DType::INT));

    // Todo: array_push, array_merge

    // Type functions
    // intval
    FunctionSymbolTable *intval_table = new FunctionSymbolTable("intval");
    Param p11("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("intval", intval_table, {p11}, DataType(DType::INT));

    // floatval
    FunctionSymbolTable *floatval_table = new FunctionSymbolTable("floatval");
    Param p12("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("floatval", floatval_table, {p12}, DataType(DType::FLOAT));

    // strval
    FunctionSymbolTable *strval_table = new FunctionSymbolTable("strval");
    Param p13("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("strval", strval_table, {p13}, DataType(DType::STRING));

    // boolval
    FunctionSymbolTable *boolval_table = new FunctionSymbolTable("boolval");
    Param p14("value", {DataType(DType::INT), DataType(DType::FLOAT), DataType(DType::STRING)});
    global_table.add_function("boolval", boolval_table, {p14}, DataType(DType::BOOL));

    // Utility
    // exit
    FunctionSymbolTable *exit_table = new FunctionSymbolTable("exit");
    Param p15("status", {DataType(DType::INT), DataType(DType::STRING)});
    global_table.add_function("exit", exit_table, {p15}, DataType(DType::VOID));

    // Exception class
    ClassSymbolTable *exception_table = new ClassSymbolTable("Exception");
    exception_table->add_class_variable("message", AccessSpecifier::PROTECTED, {DataType(DType::STRING)});
    FunctionSymbolTable *get_msg = new FunctionSymbolTable("getMessage", exception_table);
    exception_table->add_method("getMessage", AccessSpecifier::PUBLIC, get_msg, DataType(DType::STRING));
    global_table.add_class("Exception", exception_table);
}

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

bool PHPSemanticActions::is_loop(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT &&
           (node->get_value() == "WhileStatement" ||
            node->get_value() == "ForStatement" || node->get_value() == "ForeachStatement");
}

bool PHPSemanticActions::is_loop_block(const AST_Node *node) const
{

    const AST_Node *parent = node->get_parent();

    return parent && node->get_type() == Node::BLOCK && this->is_loop(parent);
}

bool PHPSemanticActions::is_return(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT && node->get_value() == "return";
}

bool PHPSemanticActions::is_if_statement(const AST_Node *node) const
{
    return node->get_type() == Node::STATEMENT && node->get_value() == "IfStatement";
}

bool PHPSemanticActions::is_else_statement(const AST_Node *node) const
{
    return node->get_type() == Node::BLOCK && node->get_value() == "Else";
}

bool PHPSemanticActions::is_void_return_type(const AST_Node *return_type) const
{
    return return_type->get_value() == "void";
}

bool PHPSemanticActions::is_array_element(const AST_Node *expression)
{
    // TODO: Implement this
    return false;
}
bool PHPSemanticActions::is_variable(const AST_Node *expression) const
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
        const SymtableElement &elem = this->current_table()->get_symbol(lead_obj->get_value());

        lead_obj_types = elem.get_data_types();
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

        if (lead_obj->get_rightmost_child()->get_type() != AST_Node::NodeType::IDENTIFIER &&
            lead_obj->get_rightmost_child()->get_type() != AST_Node::NodeType::FUNCTION_CALL)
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

            if (!class_table->member_exists(prop->get_value()))
            {
                throw std::runtime_error("Property " + prop->get_value() + " not found in class " + instance_of);
            }

            if (!class_table->member_accessible(prop->get_value(), previous_this))
            {
                throw std::runtime_error("Property " + prop->get_value() + " is not accessible");
            }

            if (prop->get_type() == AST_Node::NodeType::FUNCTION_CALL)
            {
                this->semantic_function_call(prop, class_table->get_method_symbol_table(prop->get_value()));
            }

            const SymtableElement &elem = class_table->get_symbol(prop->get_value());

            new_types.insert(elem.get_data_types().begin(), elem.get_data_types().end());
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

std::unordered_set<DataType> PHPSemanticActions::validate_array_access(const AST_Node *array_access)
{

    const AST_Node *var = array_access;

    std::unordered_set<DataType> var_types = this->current_table()->get_symbol(var->get_value()).get_data_types();

    std::unordered_set<DataType> comp = this->determine_compatible_set(var_types, "[]");
    std::unordered_set<DataType> result = {};

    for (const DataType &dt : comp)
    {
        std::cout << "compatible type: " << dt << std::endl;
    }

    if (comp.size() == 0)
    {
        throw std::runtime_error("Subscript operator not allowed on variable " + var->get_value());
    }

    for (size_t i = 0; i < array_access->get_children_count(); i++)
    {
        const AST_Node *array_idx = array_access->get_child(i);
        std::unordered_set<DataType> idx_types = this->infer_type(array_idx);

        for (const DataType &dt : idx_types)
        {
            std::cout << "index type: " << dt << std::endl;
        }

        std::unordered_set<DataType> comp = this->determine_compatible_set(var_types, idx_types, "[]");
        if (comp.size() == 0)
        {
            throw std::runtime_error("Bad array access");
        }

        var_types = comp;
    }

    return var_types;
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
            throw std::runtime_error("Type incompatibility detected in assign");
        }
    }

    if (right_side_types.size() == 0)
    {
        throw std::runtime_error("Type incompatibility detected");
    }
    else if ((right_side_types.size() == 1 && (*right_side_types.begin()).type_name == DType::VOID))
    {
        throw std::runtime_error("Cannot assign void type");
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
    bool is_var = this->is_variable(leftside);
    if (is_var && this->current_table()->variable_exists(leftside->get_value()))
    {
        std::cout << "printing table" << std::endl;
        this->current_table()->print();
        return this->current_table()->get_symbol(leftside->get_value()).is_static_typed();
    }

    return is_object_property(leftside);
}

void PHPSemanticActions::semantic_return(const AST_Node *return_stmt)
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
    const SymtableElement &elem = lookup_table->get_symbol(function_name);

    const std::unordered_set<DataType> &return_types = elem.get_data_types();

    std::unordered_set<DataType> compatible = this->determine_compatible_set(return_types, types, "return", true);

    if (compatible.size() == 0)
    {
        throw std::runtime_error("Type incompatibility detected in return");
    }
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

    // Downcast is 100% safe
    FunctionSymbolTable *function_table = static_cast<FunctionSymbolTable *>(this->current_table());

    function_table->add_reference(id, &elem);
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

    // if (definition->get_children_count() != 4)
    // {
    //     // Return is missing - error
    //     throw std::runtime_error("Non-constructor function must have a specified return type");
    // }

    this->ensure_return_all_paths(definition);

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
        throw std::runtime_error("Constructor cannot have a return type");
    }
    definition->print();

    this->ensure_return_all_paths(definition);

    const AST_Node *methodBody = definition->get_rightmost_child();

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
    return op == "&&" || op == "||" || op == "!";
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

        if (left_type == DType::BOOL && (right_type == DType::INT || right_type == DType::FLOAT))
        {
            return DType::BOOL;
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
    else if (is_relational_op(op))
    {
        if (op == "<" || op == ">" || op == "<=" || op == ">=" || op == "==" || op == "!=")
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
        bool left_bool = left_type == DType::BOOL || left_type == DType::INT || left_type == DType::FLOAT;
        bool right_bool = right_type == DType::BOOL || right_type == DType::INT || right_type == DType::FLOAT;

        if (left_bool && right_bool)
        {
            return DType::BOOL;
        }

        return DType::UNKNOWN;
    }
    else if (op == ".")
    {

        // Compatibility:
        // STRING . STRING, STRING . INT, STRING . FLOAT, INT . STRING, FLOAT . STRING, STRING . BOOL, BOOL . STRING

        if (left_type == DType::STRING && right_type == DType::STRING)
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
        if (operand.type_name == DType::ARRAY || operand.type_name == DType::DICTIONARY)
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

bool PHPSemanticActions::semantic_condition(const AST_Node *condition)
{
    this->perform_semantic_action(condition); // Condition

    std::unordered_set<DataType> expression_types = this->infer_type(condition);
    std::unordered_set<DataType> compatible = this->determine_compatible_set({DataType(DType::BOOL)}, expression_types, "condition", true);

    return compatible.size() > 0;
}

void PHPSemanticActions::semantic_function_call(const AST_Node *call, FunctionSymbolTable *existing_function_table)
{

    // Does the function exist?
    // If ctor, look for class name and in that class look for __construct

    const AST_Node *parent = call->get_parent();

    bool is_ctor = parent != nullptr && parent->get_value() == "new";

    std::string name = call->get_value();

    const SymtableElement *elem = nullptr;

    FunctionSymbolTable *function_table = existing_function_table;

    if (function_table == nullptr)
    {

        if (is_ctor)
        {
            // Look for __construct
            // If not found, throw error
            if (!this->global_table().class_exists(name))
            {
                throw std::runtime_error("Class " + name + " not found");
            }

            ClassSymbolTable *class_table = this->global_table().get_class_symbol_table(name);

            // Function_exists checks only in the class, not in the parent classes - which is correct
            // Ctors are not inherited
            if (!class_table->function_exists("__construct"))
            {
                throw std::runtime_error("Constructor not found in class " + name);
            }

            elem = &class_table->get_symbol_no_parent("__construct");
            function_table = class_table->get_method_symbol_table("__construct");
        }
        else
        {
            if (!this->global_table().function_exists(name))
            {
                throw std::runtime_error("Function " + name + " not found");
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

        if (function_table->is_method())
        {
            name = function_table->get_class()->get_class_name() + "::" + name;
        }
    }

    // Check if the function is called with correct number of arguments

    FunctionSymbolData *data = static_cast<FunctionSymbolData *>(elem->symbol_type.data);

    if (call->get_children_count() != data->get_parameters().size())
    {
        throw std::runtime_error("Function " + name + " called with incorrect number of arguments");
    }

    // TODO: Check parameters if the types are compatible
    const std::vector<FunctionSymbolData::FunctionParameter> &parameters = data->get_parameters();

    for (size_t i = 0; i < call->get_children_count(); i++)
    {
        const AST_Node *arg = call->get_child(i);

        arg->print();
        std::cout << "arg get type " << static_cast<int>(arg->get_type()) << std::endl;

        const FunctionSymbolData::FunctionParameter &param = parameters[i];

        this->perform_semantic_action(arg);

        std::unordered_set<DataType> arg_types = this->infer_type(arg);

        std::unordered_set<DataType> param_types = function_table->get_symbol(param.name).get_data_types();

        std::unordered_set<DataType> compatible = this->determine_compatible_set(param_types, arg_types, "=", true);

        if (compatible.size() == 0)
        {
            std::stringstream ss;
            ss << "Parameter `" << param.name << "` in function " << name << " was provided with incompatible type, expected: ";
            for (const DataType &dt : param_types)
            {
                ss << dt << " ";
            }

            throw std::runtime_error(ss.str());
        }
    }
}

void PHPSemanticActions::semantic_try_catch_finally(const AST_Node *try_catch_finally)
{
    const AST_Node *try_block = try_catch_finally->get_leftmost_child();

    this->perform_semantic_action(try_block);

    for (size_t i = 1; i < try_catch_finally->get_children_count(); i++)
    {
        const AST_Node *block = try_catch_finally->get_child(i);
        if (block->get_value() == "Catch")
        {
            const AST_Node *exception = block->get_leftmost_child();
            const AST_Node *alias = exception->get_leftmost_child();

            DataType exception_type =
                *(DataType::from_string(exception->get_value(), Language::PHP).begin());

            if (!exception_type.is_instance_of("Exception"))
            {
                throw std::runtime_error("Type compatible with `Exception` expected, got " + exception->get_value() + " in catch");
            }

            this->perform_semantic_action(block->get_rightmost_child());
        }
        else if (block->get_value() == "Finally")
        {
            this->perform_semantic_action(block->get_leftmost_child());
        }
    }
}

void PHPSemanticActions::semantic_if_statement(const AST_Node *if_stmt)
{

    const AST_Node *condition = if_stmt->get_leftmost_child();
    const AST_Node *block = if_stmt->get_child(1);

    if (!this->semantic_condition(condition))
    {
        throw std::runtime_error("Type incompatibility detected in condition");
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

void PHPSemanticActions::semantic_throw(const AST_Node *throw_stmt)
{
    const AST_Node *exception = throw_stmt->get_leftmost_child();

    this->perform_semantic_action(exception);

    std::unordered_set<DataType> exception_type = this->infer_type(exception);

    if (exception_type.size() != 1 || !(*exception_type.begin()).is_instance_of("Exception"))
    {
        throw std::runtime_error("Only expressions of type `Exception` can be thrown");
    }
}

void PHPSemanticActions::semantic_for_loop(const AST_Node *for_loop)
{

    const AST_Node *init = for_loop->get_leftmost_child();
    const AST_Node *condition = for_loop->get_child(1);
    const AST_Node *increment = for_loop->get_child(2);
    const AST_Node *block = for_loop->get_child(3);

    this->perform_semantic_action(init);
    if (!this->semantic_condition(condition))
    {
        throw std::runtime_error("Type incompatibility detected in condition");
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
    const AST_Node *key = foreach_loop->get_children_count() == 4 ? foreach_loop->get_child(1) : nullptr;
    const AST_Node *value = foreach_loop->get_child(foreach_loop->get_children_count() / 2);
    const AST_Node *block = foreach_loop->get_rightmost_child();

    this->perform_semantic_action(array);

    std::unordered_set<DataType> array_types = this->infer_type(array);

    std::unordered_set<DataType> compatible =
        this->determine_compatible_set(array_types, "[]");

    if (compatible.size() == 0)
    {
        throw std::runtime_error("Foreach argument must be an array");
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
            throw std::runtime_error("Argument #" + std::to_string(i + 1) + " in echo is of incompatible type");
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
                throw std::runtime_error("Type incompatibility detected in condition");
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
                throw std::runtime_error("Detected " + val + " statement outside of loop");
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
