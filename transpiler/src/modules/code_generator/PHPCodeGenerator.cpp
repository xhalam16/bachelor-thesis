#include "code_generator/PHPCodeGenerator.hpp"
#include "utils/StrUtils.hpp"
#include "semantics/core/SemanticActions.hpp"
#include "utils/Utility.hpp"

PHPCodeGenerator::PHPCodeGenerator(char separator)
    : CodeGenerator(separator), include_braces(true)
{
}

PHPCodeGenerator::PHPCodeGenerator(std::ostream &output, char separator)
    : CodeGenerator(output, separator), include_braces(true)
{
}

PHPCodeGenerator::PHPCodeGenerator(const std::string &output_file, char separator)
    : CodeGenerator(output_file, separator), include_braces(true)
{
}

void PHPCodeGenerator::preamble()
{
    this->write("<?php\n");
}

void PHPCodeGenerator::postamble()
{
    this->write("\n?>");
}

void PHPCodeGenerator::postgenerate_action()
{
    // No specific action needed after generation
}

std::string PHPCodeGenerator::translate_operators(const std::string &op, bool short_circuit)
{
    // Translate Python operators to PHP operators

    if (op == "and")
    {
        return short_circuit ? "&&" : "&";
    }
    else if (op == "or")
    {
        return short_circuit ? "||" : "|";
    }
    else if (op == "not")
    {
        return "!";
    }
    else if (op == "+")
    {
        return "+";
    }
    else if (op == ":=")
    {
        return "=";
    }
    else if (op == "concat")
    {
        return ".";
    }
    else if (op == "//")
    {
        return "intdiv";
    }

    return op;
}

std::string PHPCodeGenerator::translate_identifiers(const std::string &id)
{

    // Translate Python identifiers to PHP identifiers
    if (id == "self")
    {
        return "this";
    }
    else if (id == "__init__")
    {
        return "__construct";
    }
    else if (id == "int")
    {
        return "intval";
    }
    else if (id == "str")
    {
        return "strval";
    }
    else if (id == "float")
    {
        return "floatval";
    }
    else if (id == "bool")
    {
        return "boolval";
    }
    else if (id == "str_len")
    {
        return "strlen";
    }
    else if (id == "len")
    {
        return "count";
    }
    else if (id == "type")
    {
        return "gettype";
    }

    return id;
}

std::string PHPCodeGenerator::translate_datatypes(const DataType &type, bool nullable)
{
    // Translate PHP datatypes to Python datatypes
    DataType::DataTypeEnum type_enum = type.type_name;
    std::string res("");
    switch (type_enum)
    {
    case DataType::DataTypeEnum::INT:
        res = "int";
        break;
    case DataType::DataTypeEnum::FLOAT:
        res = "float";
        break;
    case DataType::DataTypeEnum::STRING:
        res = "string";
        break;
    case DataType::DataTypeEnum::BOOL:
        res = "bool";
        break;
    case DataType::DataTypeEnum::DICTIONARY:
    case DataType::DataTypeEnum::ARRAY:
        res = "array";
        break;
    case DataType::DataTypeEnum::NIL:
        res = "null";
        break;
    case DataType::DataTypeEnum::VOID:
        res = "void";
        break;
    case DataType::DataTypeEnum::CLASS_INSTANCE:

        res = type.additional_info.value();
        break;
    default:
        break;
    }

    if (nullable && res != "null")
    {
        res = "?" + res;
    }

    return res;
}

bool PHPCodeGenerator::translate_built_in_functions(const AST_Node *node)
{
    // todo
    const std::string &func_name = node->get_value();
    if (func_name == "print")
    {
        this->write("echo ");
        this->generate_function_args(node);
        return true;
    }

    return false;
}

void PHPCodeGenerator::generate_assign(const AST_Node *node, bool generate_type)
{
    // Avoid warning for unused variable
    // generate_type is not relevant in PHP
    UNUSED(generate_type);
    // todo
    const AST_Node *lhs = node->get_leftmost_child();
    const AST_Node *rhs = node->get_rightmost_child();
    const std::string &oper = node->get_value();

    this->generate(lhs);
    this->write(" " + this->translate_operators(oper) + " ");
    this->generate(rhs);
    // this->writeSeparator();
}

void PHPCodeGenerator::generate_function_def(const AST_Node *node, bool is_method)
{
    // todo
    const AST_Node *func_name = node->get_leftmost_child();
    const AST_Node *func_params = node->get_child(1);
    const AST_Node *return_type = node->get_children_count() == 4 ? node->get_child(2) : nullptr;
    const AST_Node *func_body = node->get_rightmost_child();
    bool is_constructor = func_name->get_value() == "__init__";
    this->write("function ");
    // this->generate(func_name);
    if (is_method && !is_constructor)
    {
        // to_access_specifier(mod);
        member_name_to_access_specifier(func_name->get_value());
        // set_access_specifier(AccessSpecifier::PROTECTED);
        this->write(this->unmangle_name(func_name->get_value(), get_access_specifier()));
    }
    else
    {
        this->generate(func_name);
    }
    this->write("(");
    this->generate(func_params);
    this->write(")");

    if (!is_constructor)
    {
        this->write(": ");
        if (return_type != nullptr)
        {
            std::string annotation = this->generate_type_annotation(DataType::from_string(return_type->get_value(), Language::PYTHON));
            this->write(annotation);
        }
        else
        {
            this->write("void");
        }
    }

    this->writeLn();
    this->generate(func_body);
}

void PHPCodeGenerator::generate_function_params(const AST_Node *params)
{
    size_t start_idx = this->in_class() ? 1 : 0;
    for (size_t i = start_idx; i < params->get_children_count(); i++)
    {
        const AST_Node *param = params->get_child(i);
        const AST_Node *datatype = param;
        const AST_Node *param_name = param->get_child(0);

        this->write(this->generate_type_annotation(DataType::from_string(datatype->get_value(), Language::PYTHON)));
        this->write(" ");
        this->generate(param_name);
        if (i < params->get_children_count() - 1)
        {
            this->write(", ");
        }
    }
}

std::string PHPCodeGenerator::unmangle_name(const std::string &var_name, AccessSpecifier spec)
{
    // Unmangle the name based on the access specifier
    if (spec == AccessSpecifier::PRIVATE)
    {
        return var_name.substr(2);
    }
    else if (spec == AccessSpecifier::PROTECTED)
    {
        return var_name.substr(1);
    }

    return var_name;
}

void PHPCodeGenerator::generate_class_variables(std::vector<std::pair<std::string, const SymtableElement *>> class_variables)
{
    for (const auto &entry : class_variables)
    {
        const std::string &var_name = entry.first;
        const SymtableElement *var = entry.second;

        member_name_to_access_specifier(var_name);
        this->write(access_spec_to_string() + " ");
        this->write(this->generate_type_annotation(var->possible_data_types));
        this->write(" ");
        this->write("$" + this->unmangle_name(var_name, get_access_specifier()), true);
        this->writeLn();
    }
}

void PHPCodeGenerator::generate_class_def(const AST_Node *class_def)
{
    const AST_Node *class_name = class_def->get_leftmost_child();
    const AST_Node *class_body = class_def->get_rightmost_child();
    const AST_Node *inheritance = class_def->get_children_count() == 3 ? class_def->get_child(1) : nullptr;

    this->set_current_class(GlobalSymbolTable::get_instance().get_class_symbol_table(class_name->get_value()));

    std::vector<std::pair<std::string, const SymtableElement *>> class_variables = this->get_current_class()->get_all_class_variables();

    this->write("class ");
    this->generate(class_name);
    if (inheritance != nullptr)
    {
        this->write(" extends ");
        this->generate(inheritance);
    }
    this->writeLn(" {");

    // Generate class variables
    this->generate_class_variables(class_variables);

    this->include_braces = false;
    this->generate(class_body);
    this->include_braces = true;

    this->writeLn("}");
    this->reset_current_class();
}

bool PHPCodeGenerator::is_shortcircuting_op(const AST_Node *node) const
{
    return node->get_value() == "and" || node->get_value() == "or";
}

bool PHPCodeGenerator::check_for_triple_equals(const AST_Node *node, const AST_Node **a, const AST_Node **b)
{
    // Check for triple equals (===) and not equals (!==)
    const AST_Node *left = node->get_child(0);
    const AST_Node *right = node->get_child(1);

    const std::string &right_op = right->get_value();
    const std::string &left_op = left->get_value();

    bool left_comparison = left_op == "==" || left_op == "!=";
    bool right_comparison = right_op == "==" || right_op == "!=";

    if (!left_comparison || !right_comparison)
    {
        std::cout << "Not a comparison operator" << std::endl;
        return false;
    }

    if (node->get_value() == "or")
    {
        if (left_op != "!=" && right_op != "!=")
        {
            return false;
        }
    }
    else if (node->get_value() == "and")
    {
        if (left_op != "==" && right_op != "==")
        {
            return false;
        }
    }

    if (left_op != right_op)
    {
        // Different comparison operators
        std::cout << "Different comparison operators" << std::endl;
        return false;
    }

    const AST_Node *left_operand_1 = left->get_child(0);
    bool left_operand_1_type = left_operand_1->get_value() == "type";
    const AST_Node *left_operand_2 = left->get_child(1);
    bool left_operand_2_type = left_operand_2->get_value() == "type";

    const AST_Node *right_operand_1 = right->get_child(0);
    bool right_operand_1_type = right_operand_1->get_value() == "type";
    const AST_Node *right_operand_2 = right->get_child(1);
    bool right_operand_2_type = right_operand_2->get_value() == "type";

    if (left_operand_1_type && left_operand_2_type &&
        right_operand_1_type && right_operand_2_type)
    {
        // All operands are type checks - not allowed
        std::cout << "All operands are type checks" << std::endl;
        return false;
    }

    if (left_operand_1_type || left_operand_2_type)
    {
        if (left_operand_1_type != left_operand_2_type)
        {
            std::cout << "Left operand types do not match" << std::endl;
            return false;
        }
    }
    else if (right_operand_1_type || right_operand_2_type)
    {
        if (right_operand_1_type != right_operand_2_type)
        {
            std::cout << "Right operand types do not match" << std::endl;
            return false;
        }
    }
    else
    {
        // Neither operand is a type check
        std::cout << "Neither operand is a type check" << std::endl;
        return false;
    }
    // Now we know that atleast one side has a type check
    if (left_operand_1_type)
    {
        // left side is type check
        const AST_Node *left_arg = left_operand_1->get_child(0);
        const AST_Node *right_arg = left_operand_2->get_child(0);

        if (!left_arg->equals(right_operand_1) && !left_arg->equals(right_operand_2))
        {
            std::cout << "Left operand types do not match" << std::endl;
            return false;
        }

        if (!right_arg->equals(right_operand_1) && !right_arg->equals(right_operand_2))
        {
            std::cout << "Right operand types do not match" << std::endl;
            return false;
        }

        *a = right_operand_1;
        *b = right_operand_2;
        return true;
    }
    else
    {
        // right side is type check
        const AST_Node *left_arg = right_operand_1->get_child(0);
        const AST_Node *right_arg = right_operand_2->get_child(0);

        if (!left_arg->equals(left_operand_1) && !left_arg->equals(left_operand_2))
        {
            std::cout << "Left operand types do not match" << std::endl;
            return false;
        }

        if (!right_arg->equals(left_operand_1) && !right_arg->equals(left_operand_2))
        {
            std::cout << "Right operand types do not match" << std::endl;
            return false;
        }

        *a = left_operand_1;
        *b = left_operand_2;

        return true;
    }

    return false;
}

void PHPCodeGenerator::generate_bin_op(const AST_Node *node)
{
    // Generate code for a binary operation node
    const AST_Node *left = node->get_child(0);
    const AST_Node *right = node->get_child(1);
    std::string op = this->translate_operators(node->get_meta_or_val());

    if (node->get_value() == "//")
    {
        this->write(op + "(");
        this->generate(left);
        this->write(", ");
        this->generate(right);
        this->write(")");
        return;
    }

    if (node->get_value() == "and" || node->get_value() == "or")
    {
        // Check for potential === and !==
        // a === b <=> a == b and type(a) == type(b), or possibly other way around
        // a !== b <=> a != b or type(a) != type(b), or possibly other way around

        const AST_Node *a = nullptr;
        const AST_Node *b = nullptr;
        if (check_for_triple_equals(node, &a, &b))
        {
            this->generate_expression_operand(a);
            std::string op = node->get_value() == "and" ? "===" : "!==";
            this->write(" " + op + " ");
            this->generate_expression_operand(b);
            return;
        }
    }

    this->generate_expression_operand(left);

    // bool non_short_circuit = is_shortcircuting_op(node);

    this->write(" " + op + " ");

    this->generate_expression_operand(right);
}

void PHPCodeGenerator::generate_unary_op(const AST_Node *node)
{
    // Generate code for a unary operation node
    std::string translated = this->translate_operators(node->get_value());
    // Preincrement and predecrement

    // if (translated != "" && translated != "+" && translated != "-")
    // {
    //     translated += " ";
    // }

    this->write(translated);
    const AST_Node *operand = node->get_child(0);
    this->generate_expression_operand(operand);
}

void PHPCodeGenerator::generate_if_statement(const AST_Node *node)
{
    // Generate code for an if statement node
    std::string structure = node->get_value() == "ElseIfStatement" ? "else if" : "if";
    this->write(structure + " (");
    // this->generate_condition(node->get_child(0));
    this->generate(node->get_child(0)); // Condition
    this->writeLn(")");
    this->generate(node->get_child(1)); // Body

    for (size_t i = 2; i < node->get_children_count(); i++)
    {
        const AST_Node *blck = node->get_child(i);
        if (blck->get_value() == "ElseIfStatement")
        {
            this->generate_if_statement(blck);
        }
        else if (blck->get_value() == "Else")
        {
            this->writeLn("else");
            this->generate(blck); // Body
        }
    }
}

void PHPCodeGenerator::generate_while_statement(const AST_Node *node)
{
    // Generate code for a while statement node
    this->write("while (");
    this->generate(node->get_child(0)); // Condition
    this->writeLn(")");
    this->generate(node->get_child(1)); // Body
}

void PHPCodeGenerator::generate_try_catch_finally_statement(const AST_Node *node)
{
    const AST_Node *try_block = node->get_leftmost_child();

    this->writeLn("try");
    this->generate(try_block);

    for (size_t i = 1; i < node->get_children_count(); i++)
    {
        const AST_Node *block = node->get_child(i);
        if (block->get_value() == "Catch")
        {
            this->write("catch (");
            const AST_Node *exception = block->get_leftmost_child();
            const AST_Node *alias = exception->get_leftmost_child();
            const AST_Node *body = block->get_rightmost_child();

            this->write(exception->get_value());
            if (alias != nullptr)
            {
                this->write(" ");
                this->generate(alias);
            }
            this->writeLn(")");

            this->generate(body);
        }
        else if (block->get_value() == "Finally")
        {
            this->writeLn("finally");
            this->generate(block->get_leftmost_child());
        }
    }
}

void PHPCodeGenerator::generate_object_chain(const AST_Node *node)
{
    const AST_Node *lead = node;
    do
    {
        // Object chaining
        lead = lead->get_rightmost_child();
        this->write("->");

        if (lead->get_type() == Node::IDENTIFIER)
        {
            std::string value = lead->get_value();
            this->write(value);
        }
        else if (lead->get_type() == Node::FUNCTION_CALL)
        {
            this->generate_function_call(lead);
        }
        else if (lead->get_type() == Node::ARRAY_ACCESS)
        {
            // this->generate(lead);
            this->generate_variable_starting_construct(lead);
        }

    } while (lead->get_rightmost_child() != nullptr &&
             (lead->get_rightmost_child()->get_type() == Node::IDENTIFIER ||
              lead->get_rightmost_child()->get_type() == Node::FUNCTION_CALL ||
              lead->get_rightmost_child()->get_type() == Node::ARRAY_ACCESS));
}

void PHPCodeGenerator::generate_iterable(const AST_Node *node)
{
    // Generate code for an iterable node
    // If it is: xx...x.items() or or xx...x.values() - emit the .items() or .values() method
    // If it is an enumerate(x) - write x

    const AST_Node *iterable_last = node->get_furthest_right_child();
    bool is_object_property = SemanticActions::is_object_property(node);
    bool is_dot_value = is_object_property && iterable_last->get_type() == Node::FUNCTION_CALL && iterable_last->get_value() == "values";
    bool is_dot_items = is_object_property && iterable_last->get_type() == Node::FUNCTION_CALL && iterable_last->get_value() == "items";
    bool is_enumerate = node->get_type() == Node::FUNCTION_CALL && node->get_value() == "enumerate";

    if (is_dot_items || is_dot_value)
    {
        AST_Node array_without_dot = *node;

        // delete array_without_dot.get_furthest_right_child();
        array_without_dot.get_furthest_right_child()->remove_self_from_parent();

        this->generate(&array_without_dot);
    }
    else if (is_enumerate)
    {
        this->generate(node->get_child(0));
    }
    else
    {
        this->generate(node);
    }
}

void PHPCodeGenerator::generate_foreach_loop(const AST_Node *node)
{
    // Generate code for a foreach loop node
    size_t children = node->get_children_count();
    const AST_Node *key = children == 4 ? node->get_leftmost_child() : nullptr;
    const AST_Node *value = children == 4 ? node->get_child(1) : node->get_leftmost_child();
    const AST_Node *iterable = children == 4 ? node->get_child(2) : node->get_child(1);
    const AST_Node *body = node->get_rightmost_child();

    this->write("foreach (");
    this->generate_iterable(iterable);
    this->write(" as ");

    if (key != nullptr)
    {
        this->generate(key);
        this->write(" => ");
    }

    this->generate(value);
    this->writeLn(")");
    this->generate(body);
}

void PHPCodeGenerator::transpile_comment(const std::string &comment)
{
    // Generate code for a comment node
    std::string trimmed_comment = comment;
    StrUtils::trim_whitespace(trimmed_comment);
    if (!trimmed_comment.empty())
        this->writeLn("// " + trimmed_comment);
}

void PHPCodeGenerator::generate_ml_comment(const AST_Node *node)
{
    // Generate code for a multi-line comment node
    std::vector<std::string> lines = StrUtils::split(node->get_value(), "\n");
    for ([[maybe_unused]] const auto &_ : lines)
    {
        this->generate_comment(node);
    }
}

void PHPCodeGenerator::generate(const AST_Node *node)
{
    const Node type = node->get_type();

    std::cout << "type is " << node->type_to_string() << std::endl;

    switch (type)
    {
    case Node::NIL:
        this->write("null");
        break;
    case Node::BOOLEAN:
        this->write(node->get_value() == "True" ? "true" : "false");
        break;
    case Node::NUMBER:
    case Node::STRING:
        this->write(node->get_value());
        break;

    case Node::ARRAY_ACCESS:
    case Node::VARIABLE:
        // this->write("$" + node->get_value());
        this->write("$");
        this->generate_variable_starting_construct(node);
        break;

    case Node::ASSIGN:
        this->generate_assign(node);
        break;

    case Node::FUNCTION:
        this->generate_function_def(node);
        break;

    case Node::IDENTIFIER:
        this->write(this->translate_identifiers(node->get_value()));
        break;

    case Node::FUNCTION_PARAMS:
        this->generate_function_params(node);
        break;

    case Node::CLASSDEF:
        this->generate_class_def(node);
        break;

    case Node::ACCESS_MODIFIER:
        this->write(node->get_value() + " ");
        this->generate(node->get_rightmost_child());
        break;

    case Node::METHOD:
        this->generate_function_def(node, true);
        break;

    case Node::BLOCK:
    {
        // this->indent_level++;
        bool braces = this->include_braces;
        this->include_braces = true;
        if (braces)
            this->write_with_indent("{\n");

        this->increment_indent();
        std::vector<const AST_Node *> children = node->get_children_mixed();
        for (size_t i = 0; i < children.size(); i++)
        {
            this->write_current_indent();
            this->generate(children[i]);
            this->ensure_separator(children[i]);
        }

        this->decrement_indent();
        if (braces)
            this->write_with_indent("}\n");
        // this->indent_level--;
        break;
    }
    case Node::BIN_OP:
        this->generate_bin_op(node);
        break;
    case Node::UN_OP:
        this->generate_unary_op(node);
        break;
    case Node::ARRAY:
        this->generate_array_literal(node);
        break;
    case Node::DICT:
        this->write("array(");
        for (size_t i = 0; i < node->get_children_count(); i++)
        {
            const AST_Node *key = node->get_child(i);
            const AST_Node *value = key->get_leftmost_child();
            this->write(key->get_value() + " => ");
            this->generate(value);
            if (i < node->get_children_count() - 1)
            {
                this->write(", ");
            }
        }
        this->write(")");
        break;
    case Node::FUNCTION_CALL:
        // todo: is ctor? add `new` keyword
        std::cout << "function call is " << node->get_value() << std::endl;
        if (this->translate_built_in_functions(node))
        {
            return;
        }

        if (GlobalSymbolTable::get_instance().class_exists(node->get_value()))
        {
            this->write("new ");
        }

        this->generate_function_call(node);
        break;

    case Node::STATEMENT:
    {
        const std::string &stmt = node->get_value();
        if (stmt == "global")
        {
            this->write("global ");
            this->generate_function_args(node);
            this->writeSeparator();
        }
        else if (stmt == "return")
        {
            this->write("return ");
            this->generate(node->get_rightmost_child());
            this->writeSeparator();
        }
        else if (stmt == "break" || stmt == "continue")
        {
            this->write(stmt, true);
        }
        else if (stmt == "IfStatement")
        {
            this->generate_if_statement(node);
        }
        else if (stmt == "WhileStatement")
        {
            this->generate_while_statement(node);
        }
        else if (stmt == "TryCatchFinallyStatement")
        {
            this->generate_try_catch_finally_statement(node);
        }
        else if (stmt == "Throw")
        {
            this->write("throw ");
            this->generate(node->get_rightmost_child());
            this->writeSeparator();
        }
        else if (stmt == "ForeachStatement")
        {
            this->generate_foreach_loop(node);
        }

        break;
    }
    case Node::COMMENT:
        this->generate_comment(node);
        break;
    case Node::ML_COMMENT:
        this->generate_ml_comment(node);
        break;

    default:
        break;
    }
}
