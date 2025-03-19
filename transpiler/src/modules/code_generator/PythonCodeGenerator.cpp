#include "code_generator/PythonCodeGenerator.hpp"
#include "utils/StrUtils.hpp"
#include "utils/VectorUtils.hpp"

inline void PythonCodeGenerator::init()
{
    this->indent_level = 0;
    this->assign_in_expression = false;
    this->current_class = nullptr;
    this->in_ctor = false;
    this->in_return = false;
}

PythonCodeGenerator::PythonCodeGenerator(char separator)
    : CodeGenerator(separator), indent(std::string(4, ' '))
{
    this->init();
}

PythonCodeGenerator::PythonCodeGenerator(std::ostream &output, char separator)
    : CodeGenerator(output, separator), indent(std::string(4, ' '))
{
    this->init();
}

PythonCodeGenerator::PythonCodeGenerator(const std::string &output_file, char separator)
    : CodeGenerator(output_file, separator), indent(std::string(4, ' '))
{
    this->init();
}

void PythonCodeGenerator::write_with_indent(const std::string &code, bool apply_separator)
{
    this->write(this->get_current_indent() + code, apply_separator);
}

std::string PythonCodeGenerator::get_current_indent()
{
    std::string result;
    for (size_t i = 0; i < this->indent_level; i++)
    {
        result += this->indent;
    }
    return result;
}

inline bool PythonCodeGenerator::is_compound_assignment(const std::string &op)
{
    // Check if the operator is a compound assignment operator
    return op == "+=" || op == "-=" || op == "*=" || op == "/=";
}

inline bool PythonCodeGenerator::is_postfix_op(const AST_Node *node)
{
    // Check if the node is a postfix operator
    const AST_Node *furthest_right = node->get_furthest_right_child(Node::FUNCTION_CALL);

    return furthest_right != nullptr && furthest_right->get_type() == Node::UN_OP && (furthest_right->get_value() == "++" || furthest_right->get_value() == "--");
}

inline void PythonCodeGenerator::generate_class_def(const AST_Node *class_def)
{
    // Generate code for a class definition node
    const AST_Node *class_name = class_def->get_leftmost_child();
    const AST_Node *class_body = class_def->get_rightmost_child();
    const AST_Node *inheritance = nullptr;
    if (class_def->get_children_count() == 3)
    {
        inheritance = class_def->get_child(1);
    }

    this->current_class = GlobalSymbolTable::get_instance().get_class_symbol_table(class_name->get_value());

    this->write("class ");
    this->generate(class_name);
    if (inheritance != nullptr)
    {
        this->write("(");
        this->generate(inheritance);
        this->write(")");
    }
    this->write(":", true);
    this->generate(class_body);
}

inline std::string PythonCodeGenerator::translate_operators(const std::string &op, bool short_circuit)
{
    // Translate PHP operators to Python operators
    if (op == "&&")
    {
        return short_circuit ? "and" : "&";
    }
    else if (op == "||")
    {
        return short_circuit ? "or" : "|";
    }
    else if (op == "!")
    {
        return "not";
    }
    else if (op == ".")
    {
        return "+";
    }
    else if (op == "++")
    {
        return "+= 1";
    }
    else if (op == "--")
    {
        return "-= 1";
    }
    else if (op == "new")
    {
        return "";
    }

    return op;
}

inline void PythonCodeGenerator::transpile_triple_equal(const AST_Node *node)
{
    // Transpile PHP's a === b <=> (a == b and type(a) == type(b))
    const AST_Node *a = node->get_child(0);
    const AST_Node *b = node->get_child(1);

    bool is_negated = node->get_value() == "!==";

    this->write("(");
    this->generate(a);
    this->write(is_negated ? " != " : " == ");
    this->generate(b);
    this->write(is_negated ? " or " : " and ");
    this->write("type(");
    this->generate(a);
    this->write(")");
    this->write(is_negated ? " != " : " == ");
    this->write("type(");
    this->generate(b);
    this->write("))");
}

inline bool PythonCodeGenerator::is_plain_variable(const AST_Node *node)
{
    // Check if the node is a plain variable
    return node->get_type() == Node::VARIABLE && (node->get_rightmost_child() == nullptr || node->get_rightmost_child()->get_type() != Node::IDENTIFIER);
}

inline void PythonCodeGenerator::transpile_prefix_op(const AST_Node *node, bool walrus)
{
    // Transpile PHP's ++x and --x to x += 1 and x -= 1 (or x := x + 1, x := x - 1 when walrus is true)

    const AST_Node *op = node;
    const AST_Node *operand = op->get_child(0);

    const std::string &op_val = op->get_value();

    if (op_val != "++" && op_val != "--")
    {
        this->write(op_val);
        this->generate(operand);
        return;
    }

    if (walrus)
    {
        if (this->is_plain_variable(operand))
        {

            this->write("(");
            this->generate(operand);
            this->write(" := ");
            this->generate(operand);
            this->write(" " + op_val.substr(0, 1) + " 1");
            this->write(")");
        }
        else
        {
            // This requires special handling, since Python does not support walrus operator with object chaining
            this->clear();
            throw std::runtime_error("TODO: Special handing for object chaining in conditions");
        }
    }
    else
    {
        this->generate(operand);
        this->write(" " + op_val.substr(0, 1) + "= 1");
    }
}

inline std::string PythonCodeGenerator::translate_identifiers(const std::string &id)
{
    // Translate PHP identifiers to Python identifiers
    if (id == "this")
    {
        return "self";
    }
    else if (id == "__construct")
    {
        return "__init__";
    }
    // Built-in "functions"
    else if (id == "echo")
    {
        return "print";
    }
    else if (id == "strlen" || id == "count")
    {
        return "len";
    }
    else if (id == "intval")
    {
        return "int";
    }
    else if (id == "strval")
    {
        return "str";
    }
    else if (id == "floatval")
    {
        return "float";
    }
    else if (id == "boolval")
    {
        return "bool";
    }
    else if (id == "exit")
    {
        return "sys.exit";
    }

    return id;
}

inline std::string PythonCodeGenerator::name_mangle(const std::string &name, AccessSpecifier access_specifier)
{
    // Mangle the name based on the access specifier
    if (access_specifier == AccessSpecifier::PROTECTED)
    {
        return "_" + name;
    }
    else if (access_specifier == AccessSpecifier::PRIVATE)
    {
        return "__" + name;
    }

    return name;
}

inline void PythonCodeGenerator::generate_variable_starting_construct(const AST_Node *node)
{
    // This should handle things like plain variables, object-chaining etc.

    this->write(this->translate_identifiers(node->get_value()));

    if (node->get_children_count() > 0 && node->get_type() != Node::ARRAY_ACCESS)
    {

        // Object chaining
        this->generate_object_chain(node);
    }
    else if (node->get_type() == Node::ARRAY_ACCESS)
    {
        // Array
        this->generate_array_access(node);
    }
}

inline void PythonCodeGenerator::transpile_postfix_op(const AST_Node *node, bool in_condition, bool stand_alone)
{
    // Transpile PHP's x++ and x-- to x += 1 and x -= 1 if not walrus
    // Else we have to just use the x, and increment the x in the body corresponding to the condition

    const AST_Node *op = node->get_furthest_right_child();

    const AST_Node *operand = node;

    const std::string &op_val = op->get_value();

    if (!stand_alone)
    {
        if (in_return)
            this->write("(");

        this->generate_variable_starting_construct(operand);

        if (in_return)
        {
            const std::string complement_op = op_val == "++" ? " - 1" : " + 1";
            this->write(complement_op + ")");
            this->nodes_to_increment_before.push_back(operand);
            return;
        }
    }

    if (!in_condition)
    {
        // Obtain the children BEFORE the last ++ or --
        // For now, just assume that it has one child, but TODO: object chaining
        if (!stand_alone)
            this->writeSeparator();
        // this->write(operand->get_value());

        if (!in_return)
            this->write(this->get_current_indent());
        this->generate_variable_starting_construct(operand);
        this->write(" " + op_val.substr(0, 1) + "= 1");
    }
    else
    {
        // TODO: Increment in the body
        this->nodes_to_increment_start.push_back(operand);
    }
}

inline bool PythonCodeGenerator::is_shortcircuting_op(const AST_Node *node)
{
    // Check if the node is a short-circuiting operator
    return node->get_value() == "&&" || node->get_value() == "||";
}

inline bool PythonCodeGenerator::ends_with_postfix_op(const AST_Node *node)
{
    // Check if the node ends with a postfix operator
    const AST_Node *rightmost = node->get_furthest_right_child();

    return node->get_type() == Node::VARIABLE &&
           rightmost != nullptr &&
           (rightmost->get_value() == "++" || rightmost->get_value() == "--");
}

inline void PythonCodeGenerator::generate_condition_friendly_assign(const AST_Node *node)
{
    // Use := for assignment in Python 3.8+
    // compound assignments need to be translated to simple assignments
    // So: a += 1 becomes a = a + 1
    // x++ -- needs to be reduced to only x, but it needs to get incremented in body
    // ++x -- can be converted to x := x + 1
    const AST_Node *lhs = node->get_child(0);
    const AST_Node *rhs = node->get_child(1);
    const std::string &op = node->get_value();

    // If the right-hand side is another assignment, generate it first

    // Generate assignment for the current node
    this->write("(");
    if (this->is_compound_assignment(op))
    {
        this->generate(lhs);
        this->write(" := ");
        this->generate(lhs);
        this->write(" " + op.substr(0, 1) + " ");
        // this->generate(rhs);
        // this->writeSeparator();
    }
    // else if (lhs->get_value() == "++" || lhs->get_value() == "--")
    // {
    //     this->transpile_prefix_op(lhs, true);
    // }
    else
    {
        this->write(lhs->get_value() + " := ");
        // this->generate(rhs);
        // this->writeSeparator();
    }

    if (rhs->get_type() == Node::ASSIGN)
    {
        this->generate_condition_friendly_assign(rhs);
    }
    else
    {
        this->generate(rhs);
    }
    this->write(")");
}

const std::unordered_set<DataType> &PythonCodeGenerator::get_class_member_types(const AST_Node *node)
{
    // Get the types of a node, we know that node has exactly one child

    std::string var = node->get_child(0)->get_value(); // Get var name after `this`
    return this->current_class->get_symbol(var).get_data_types();
}

inline std::string PythonCodeGenerator::translate_datatypes(DataType type, bool nullable)
{
    // Translate PHP datatypes to Python datatypes
    std::string res("");

    if (type == DataType::DataTypeEnum::CLASS_INSTANCE)
    {
        res = type.additional_info.value();
    }

    else if (type == DataType::DataTypeEnum::STRING)
    {
        res = "str";
    }
    else if (type == DataType::DataTypeEnum::ARRAY)
    {
        res = "list";
    }
    else if (type == DataType::DataTypeEnum::NIL)
    {
        res = "None";
    }
    else if (type == DataType::DataTypeEnum::INT)
    {
        res = "int";
    }
    else if (type == DataType::DataTypeEnum::FLOAT)
    {
        res = "float";
    }
    else if (type == DataType::DataTypeEnum::BOOL)
    {
        res = "bool";
    }
    else if (type == DataType::DataTypeEnum::VOID)
    {
        res = "";
    }
    else if (type == DataType::DataTypeEnum::ARRAY)
    {
        res = "list";
    }
    else if (type == DataType::DataTypeEnum::DICTIONARY)
    {
        res = "dict";
    }

    if (nullable && res != "None")
    {
        res = "Optional[" + res + "]";
    }

    return res;
}

inline std::string PythonCodeGenerator::generate_type_annotation(const std::unordered_set<DataType> &types)
{
    // Generate type annotations for variables
    auto found = std::find_if(types.begin(), types.end(), [](const DataType &type)
                              { return type.type_name != DataType::DataTypeEnum::NIL; });

    if (found == types.end())
    {
        return this->translate_datatypes(DataType::DataTypeEnum::NIL);
    }

    return this->translate_datatypes(*found, types.size() > 1);
}

inline void PythonCodeGenerator::generate_assign(const AST_Node *node, bool generate_type)
{
    // Generate code for an assignment node

    const AST_Node *lhs = node->get_child(0);
    const AST_Node *rhs = node->get_child(1);
    const std::string &op = node->get_value();

    const AST_Node *rhs_rightmost = rhs->get_furthest_right_child();

    // If the right-hand side is another assignment, generate it first
    if (rhs->get_type() == Node::ASSIGN)
    {
        this->generate_assign(rhs, generate_type);
        rhs = rhs->get_leftmost_child();
    }
    else if (rhs->get_type() == Node::UN_OP && (rhs_rightmost->get_value() == "++" || rhs_rightmost->get_value() == "--"))
    {
        // prefix operator ++ or --
        this->transpile_prefix_op(rhs, false);
        this->writeSeparator();
        rhs = rhs->get_child(0);
    }

    // Generate assignment for the current node
    this->generate(lhs);
    std::cout << "generate assign is " << generate_type << std::endl;
    if (generate_type && lhs->get_children_count() /*<*/ == 1 && lhs->get_value() == "this")
    {
        this->write(": ");
        this->write(this->generate_type_annotation(this->get_class_member_types(lhs)));
    }

    this->write(" " + op + " ");
    this->generate(rhs);
    this->writeSeparator();
}

inline void PythonCodeGenerator::generate_function_def(const AST_Node *node, bool is_method)
{
    // Generate code for a function definition node
    // If method, just need to add self as the first parameter
    const AST_Node *func_name = node->get_leftmost_child();
    const AST_Node *func_params = node->get_child(1);
    const AST_Node *return_type = node->get_children_count() == 4 ? node->get_child(2) : nullptr;
    const AST_Node *func_body = node->get_rightmost_child();

    this->write("def ");
    this->generate(func_name);
    this->write("(");

    if (is_method)
    {
        this->write(this->translate_identifiers("this")); // Self parameter
        this->write(": ");
        this->write("\"" + this->current_class->get_class_name() + "\"");

        if (func_params->get_children_count() > 0)
        {
            this->write(", ");
        }
    }

    this->generate(func_params);

    this->write(")");
    if (return_type != nullptr && return_type->get_value() != "void")
    {
        this->write(" -> ");
        std::string annotation = this->generate_type_annotation(DataType::from_string(return_type->get_value(), Language::PHP));

        this->write(annotation);
    }
    this->write(":", true);

    this->generate(func_body);
}

inline void PythonCodeGenerator::generate_function_params(const AST_Node *params)
{
    // Generate code for function parameters
    for (size_t i = 0; i < params->get_children_count(); i++)
    {
        const AST_Node *param = params->get_child(i);
        const AST_Node *datatype = param;
        const AST_Node *param_name = param->get_child(0);

        this->generate(param_name);
        this->write(": ");
        this->write(this->generate_type_annotation(DataType::from_string(datatype->get_value(), Language::PHP)));

        if (i < params->get_children_count() - 1)
        {
            this->write(", ");
        }
    }
}

inline void PythonCodeGenerator::generate_return_statement(const AST_Node *node)
{
    // Can be problematic if the return statement returns a postfix operator
    // Solution: Generate the postfix operator first, then generate the return statement
    // And return the contrary of the postfix operator
    // So:
    // return $x++ -> x += 1; return x - 1
    // this->write("return ");
    if (node->get_children_count() > 0)
    {
        std::vector<const AST_Node *> nodes_to_increment_before;

        std::function<void(const AST_Node *)> extract_postfix = [&](const AST_Node *node)
        {
            if (this->is_postfix_op(node))
            {
                nodes_to_increment_before.push_back(node);
            }
            else
            {
                for (size_t i = 0; i < node->get_children_count(); i++)
                {
                    extract_postfix(node->get_child(i));
                }
            }
        };

        extract_postfix(node);

        this->assign_in_expression = true;
        this->in_return = true;

        for (size_t i = 0; i < nodes_to_increment_before.size(); i++)
        {
            if (i != 0)
            {
                this->write(this->get_current_indent());
            }
            this->transpile_postfix_op(nodes_to_increment_before[i], false, true);
            this->writeSeparator();
        }

        if (nodes_to_increment_before.size() > 0)
        {
            this->write(this->get_current_indent());
        }
        this->write("return ");
        this->generate(node->get_child(0));

        this->in_return = false;
        this->assign_in_expression = false;
    }
    else
    {
        this->write("return");
    }
    // this->generate(node->get_child(0));
    this->writeSeparator();
}

inline bool PythonCodeGenerator::translate_built_in_functions(const AST_Node *node)
{
    const std::string &func_name = node->get_value();

    if (func_name == "intdiv")
    {
        this->generate(node->get_child(0));
        this->write(" // ");
        this->generate(node->get_child(1));

        return true;
    }
    else if (func_name == "explode")
    {
        this->generate(node->get_child(1));
        this->write(".split(");
        this->generate(node->get_child(0));
        this->write(")");
        return true;
    }
    else if (func_name == "implode")
    {
        this->generate(node->get_child(0));
        this->write(".join(");
        this->generate(node->get_child(1));
        this->write(")");
        return true;
    }

    return false;
}

inline void PythonCodeGenerator::generate_function_call(const AST_Node *node)
{

    const std::string &name = node->get_value();
    std::string n = this->translate_identifiers(name);

    this->write(n + "(");
    for (size_t i = 0; i < node->get_children_count(); i++)
    {
        this->generate(node->get_child(i));
        if (i < node->get_children_count() - 1)
        {
            this->write(", ");
        }
    }
    this->write(")");
}

inline void PythonCodeGenerator::generate_if_statement(const AST_Node *node)
{
    // Generate code for an if statement node
    this->write("if ");
    this->generate_condition(node->get_child(0));
    this->write(":", true);
    this->generate(node->get_child(1));

    for (size_t i = 2; i < node->get_children_count(); i++)
    {
        const AST_Node *blck = node->get_child(i);
        if (blck->get_value() == "ElseIfStatement")
        {
            this->write_with_indent("elif ");
            this->generate_condition(blck->get_child(0));
            this->write(":", true);
            this->generate(blck->get_child(1));
        }
        else if (blck->get_value() == "Else")
        {
            this->write_with_indent("else:", true);
            this->generate(blck);
        }
    }
}

inline void PythonCodeGenerator::generate_condition(const AST_Node *node)
{
    // All assignments MUST be brought before the condition
    this->assign_in_expression = true;
    this->generate(node);
    this->assign_in_expression = false;
}

inline void PythonCodeGenerator::generate_while_statement(const AST_Node *node)
{
    // Generate code for a while statement node
    const AST_Node *condition = node->get_leftmost_child();
    const AST_Node *body = node->get_child(1);

    this->write("while ");
    this->generate_condition(condition);
    this->write(":", true);
    this->generate(body);
}

inline void PythonCodeGenerator::generate_for_loop(const AST_Node *node)
{
    // Generate code for a for loop node
    const AST_Node *init = node->get_leftmost_child();
    const AST_Node *condition = node->get_child(1);
    const AST_Node *increment = node->get_child(2);
    const AST_Node *body = node->get_child(3);

    bool init_empty = init->get_type() == Node::EXPRESSION;
    bool condition_empty = condition->get_type() == Node::EXPRESSION;
    bool increment_empty = increment->get_type() == Node::EXPRESSION;

    // Transpile it as a while loop
    if (!init_empty)
    {
        this->generate(init);
    }

    this->write("while ");
    if (!condition_empty)
    {
        this->generate(condition);
    }
    else
    {
        this->write("True");
    }
    this->write(":", true);

    if (!increment_empty)
    {
        this->nodes_to_increment_end.push_back(increment);
    }

    this->generate(body);
}

inline void PythonCodeGenerator::generate_foreach_loop(const AST_Node *node)
{
    // Generate code for a foreach loop node
    const AST_Node *iterable = node->get_leftmost_child();
    const AST_Node *key = node->get_children_count() == 4 ? node->get_child(1) : nullptr;
    const AST_Node *var = node->get_children_count() == 4 ? node->get_child(2) : node->get_child(1);
    const AST_Node *body = node->get_rightmost_child();

    this->write("for ");
    if (key != nullptr)
    {
        this->generate(key);
        this->write(", ");
    }
    this->generate(var);
    this->write(" in ");
    this->write("(");
    this->generate(iterable);
    this->write(key != nullptr ? ".items()" : ".values()");
    this->write(" if isinstance(");
    this->generate(iterable);
    this->write(", dict) else ");
    if (key != nullptr)
    {
        this->write("enumerate(");
    }
    this->generate(iterable);
    if (key != nullptr)
    {
        this->write(")");
    }

    this->write("):", true);
    this->generate(body);
}

inline void PythonCodeGenerator::generate_expression_operand(const AST_Node *operand)
{
    // Generate code for an expression operand node
    if (operand->get_type() == Node::BIN_OP || operand->get_type() == Node::UN_OP)
    {
        this->write("(");
        this->generate(operand);
        this->write(")");
    }
    else
    {
        this->generate(operand);
    }
}

inline void PythonCodeGenerator::generate_try_catch_finally_statement(const AST_Node *node)
{
    const AST_Node *try_block = node->get_leftmost_child();

    this->write("try:", true);
    this->generate(try_block);

    for (size_t i = 1; i < node->get_children_count(); i++)
    {
        const AST_Node *block = node->get_child(i);
        if (block->get_value() == "Catch")
        {
            this->write(this->get_current_indent());
            this->write("except ");
            const AST_Node *exception = block->get_leftmost_child();
            const AST_Node *alias = exception->get_leftmost_child();

            this->write(exception->get_value());
            if (alias != nullptr)
            {
                this->write(" as ");
                this->generate(alias);
            }
            this->write(":", true);
            this->generate(block->get_rightmost_child());
        }
        else if (block->get_value() == "Finally")
        {
            this->write(this->get_current_indent());
            this->write("finally:", true);
            this->generate(block->get_leftmost_child());
        }
    }
}

inline void PythonCodeGenerator::generate_array_access(const AST_Node *node)
{
    std::cout << "generate array access" << std::endl;
    node->print();

    for (size_t i = 0; i < node->get_children_count(); i++)
    {
        const AST_Node *indx = node->get_child(i);
        if (i == node->get_children_count() - 1 && indx->get_type() == Node::UN_OP)
        {
            break;
        }
        else
        {
            this->write("[");
            this->generate(node->get_child(i));
            this->write("]");
        }
    }
}

inline void PythonCodeGenerator::generate_object_chain(const AST_Node *node)
{
    const AST_Node *lead = node;
    bool lead_this = lead->get_value() == "this";
    do
    {
        // Object chaining
        lead = lead->get_rightmost_child();

        if (lead->get_type() == Node::IDENTIFIER)
        {
            std::string value = lead->get_value();
            if (this->current_class != nullptr && lead_this)
            {
                value = this->name_mangle(value, this->current_class->get_symbol(value).access_specifier.value());
                lead_this = false;
            }

            this->write("." + value);
        }
        else if (lead->get_type() == Node::FUNCTION_CALL)
        {
            this->write(".");
            this->generate_function_call(lead);
        }

    } while (lead->get_rightmost_child() != nullptr && lead->get_rightmost_child()->get_type() == Node::IDENTIFIER);
}

inline void PythonCodeGenerator::generate_echo_statement(const AST_Node *node)
{

    this->generate_function_call(node);
    this->writeSeparator();
}

inline void PythonCodeGenerator::generate(const AST_Node *node)
{
    // Generate code for a node
    const Node type = node->get_type();

    std::cout << "Node type is " << static_cast<int>(type) << std::endl;

    switch (type)
    {

    case Node::ASSIGN:
    {
        if (this->assign_in_expression)
        {
            this->generate_condition_friendly_assign(node);
        }
        else
        {
            this->generate_assign(node, this->in_ctor);
        }
        break;
    }

    case Node::VARIABLE:
    case Node::ARRAY_ACCESS:
    {

        if (this->is_postfix_op(node))
        {
            // it ends with ++ or --
            // Could be x++ or even x->y->... or even x->y->...++
            std::cout << "ends with postfix op" << std::endl;
            this->transpile_postfix_op(node, this->assign_in_expression);
        }
        else
        {
            // Plain variable or object chaining
            this->generate_variable_starting_construct(node);
        }

        break;
    }
    case Node::NUMBER:
    case Node::BOOLEAN:
    {
        std::string boolVal = node->get_value();
        StrUtils::capitalize(boolVal);

        this->write(boolVal);

        break;
    }
    case Node::STRING:
    {

        this->write(node->get_value());
        break;
    }
    case Node::IDENTIFIER:
        this->write(this->translate_identifiers(node->get_value()));
        break;

    case Node::NIL:
        this->write("None");
        break;

    case Node::BIN_OP:
    {
        this->assign_in_expression = true;
        if (node->get_value() == "===" || node->get_value() == "!==")
        {
            this->transpile_triple_equal(node);
            break;
        }

        const AST_Node *left = node->get_child(0);
        const AST_Node *right = node->get_child(1);

        this->generate_expression_operand(left);

        bool non_short_circuit = is_shortcircuting_op(node) &&
                                 ends_with_postfix_op(right);

        std::string op = this->translate_operators(node->get_value(), !non_short_circuit);

        this->write(" " + op + " ");

        this->generate_expression_operand(right);

        // this->generate(node->get_child(1));
        this->assign_in_expression = false;
        break;
    }
    case Node::UN_OP:
    {
        std::string translated = this->translate_operators(node->get_value());
        // Preincrement and predecrement
        if (node->get_value() == "++" || node->get_value() == "--")
        {
            std::cout << "this assign in expression is " << this->assign_in_expression << std::endl;
            this->transpile_prefix_op(node, this->assign_in_expression);
        }
        else
        {
            if (translated != "" && translated != "+" && translated != "-")
            {
                translated += " ";
            }

            this->write(translated);
            const AST_Node *operand = node->get_child(0);
            this->generate_expression_operand(operand);
        }
        break;
    }
    case Node::FUNCTION:
        this->generate_function_def(node);
        break;
    case Node::METHOD:
        this->in_ctor = node->get_leftmost_child()->get_value() == "__construct";
        std::cout << "node->get_rightmost_child()->get_value() " << node->get_rightmost_child()->get_value() << std::endl;
        this->generate_function_def(node, true);
        this->in_ctor = false;
        break;
    case Node::FUNCTION_PARAMS:
        this->generate_function_params(node);
        break;
    case Node::BLOCK:
    {
        this->indent_level++;

        bool nodes_start_empty = this->nodes_to_increment_start.size() == 0;
        bool nodes_end_empty = this->nodes_to_increment_end.size() == 0;
        // for (const AST_Node *to_generate : this->nodes_to_increment_start)
        // {

        //     // this->write(this->get_current_indent());
        //     this->transpile_postfix_op(to_generate, false, true);
        //     this->writeSeparator();
        // }
        this->generate_nodes(this->nodes_to_increment_start);

        if (node->get_children_count() == 0 && nodes_start_empty && nodes_end_empty)
        {
            this->write(this->get_current_indent());
            this->write("pass", true);
        }
        else
        {
            for (size_t i = 0; i < node->get_children_count(); i++)
            {
                this->write(this->get_current_indent());
                this->generate(node->get_child(i));
            }
        }
        // this->nodes_to_increment_start.clear();

        // for (const AST_Node *to_generate : this->nodes_to_increment_end)
        // {
        //     this->transpile_postfix_op(to_generate, false, true);
        //     this->writeSeparator();
        // }

        // this->nodes_to_increment_end.clear();
        this->generate_nodes(this->nodes_to_increment_end);

        this->indent_level--;
        break;
    }
    case Node::STATEMENT:
        if (node->get_value() == "return")
        {
            this->generate_return_statement(node);
        }
        else if (node->get_value() == "global")
        {
            this->write("global ");
            this->generate_function_params(node);
            this->writeSeparator();
        }
        else if (node->get_value() == "IfStatement")
        {
            this->generate_if_statement(node);
        }
        else if (node->get_value() == "WhileStatement")
        {
            this->generate_while_statement(node);
        }
        else if (node->get_value() == "TryCatchFinallyStatement")
        {
            this->generate_try_catch_finally_statement(node);
        }
        else if (node->get_value() == "Throw")
        {
            this->write("raise ");
            this->generate(node->get_child(0));
            this->writeSeparator();
        }
        else if (node->get_value() == "ForStatement")
        {
            this->generate_for_loop(node);
        }
        else if (node->get_value() == "ForeachStatement")
        {
            this->generate_foreach_loop(node);
        }
        else if (node->get_value() == "break" || node->get_value() == "continue")
        {
            this->write(node->get_value(), true);
        }
        else if (node->get_value() == "echo")
        {
            this->generate_echo_statement(node);
        }

        break;
    case Node::CLASSDEF:
    {
        this->generate_class_def(node);
        break;
    }
    case Node::ACCESS_MODIFIER:
    {
        const AST_Node *child = node->get_rightmost_child();

        if (child->get_type() == Node::METHOD)
        {
            this->generate(child);
        }
        else
        {
            this->writeSeparator();
        }

        break;
    }
    case Node::FUNCTION_CALL:
    {
        if (this->translate_built_in_functions(node))
        {
            return;
        }

        this->generate_function_call(node);
        break;
    }
    case Node::ARRAY:
    {
        this->write("[");
        for (size_t i = 0; i < node->get_children_count(); i++)
        {
            this->generate(node->get_child(i));
            if (i < node->get_children_count() - 1)
            {
                this->write(", ");
            }
        }
        this->write("]");
        break;
    }
    case Node::DICT:
    {
        this->write("{");
        for (size_t i = 0; i < node->get_children_count(); i++)
        {
            const AST_Node *key = node->get_child(i);
            const AST_Node *value = key->get_leftmost_child();
            this->write(key->get_value() + ": ");
            this->generate(value);
            if (i < node->get_children_count() - 1)
            {
                this->write(", ");
            }
        }
        this->write("}");
        break;
    }
    }
}

inline void PythonCodeGenerator::preambule()
{
    // Write the Python preambule
    this->write("from typing import *", true);
    this->write("import sys", true);
    this->writeSeparator();
}

inline void PythonCodeGenerator::generate_nodes(std::vector<const AST_Node *> &nodes)
{
    for (const AST_Node *n : nodes)
    {
        if (this->is_postfix_op(n))
        {
            this->transpile_postfix_op(n, false, true);
            this->writeSeparator();
        }
        else
        {
            this->write(this->get_current_indent());
            this->generate(n);
        }
    }

    nodes.clear();
}

void PythonCodeGenerator::generate_code(const AST &php_ast)
{
    // Write the generated code to the output stream
    this->preambule();

    for (const auto &node : php_ast.get_root()->get_children())
    {
        this->generate(node);

        // This is here to genreate the postfix operators that are not in the body
        if (this->nodes_to_increment_start.size())
        {
            this->writeSeparator();
        }

        // for (const AST_Node *n : this->nodes_to_increment_start)
        // {
        //     this->transpile_postfix_op(n, false, true);
        //     this->writeSeparator();
        // }
        // this->nodes_to_increment_start.clear();
        this->generate_nodes(this->nodes_to_increment_start);

        this->writeLn();
        this->current_class = nullptr;
    }
}
