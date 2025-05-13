/**
 * @file CodeGenerator.cpp
 * @brief Implementation of the CodeGenerator class
 * @see CodeGenerator.hpp for specific function documentation
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#include "code_generator/core/CodeGenerator.hpp"
#include "exceptions/Exceptions.hpp"

// CTORS
CodeGenerator::CodeGenerator(char separator, const std::string &indent)
    : output_stream(nullptr), file_stream(), command_separator(separator), current_class(nullptr), indent_level(0), indent(indent)
{
}

CodeGenerator::CodeGenerator(std::ostream &output, char separator, const std::string &indent)
    : output_stream(&output), file_stream(), command_separator(separator), current_class(nullptr), indent_level(0), indent(indent)
{
}

CodeGenerator::CodeGenerator(const std::string &output_file, char separator, const std::string &indent)
    : output_stream(nullptr), file_stream(output_file), fname(output_file), command_separator(separator), current_class(nullptr), indent_level(0), indent(indent)
{
    if (!file_stream.is_open())
    {
        throw CodeGenerationError("Could not open file: " + output_file);
    }

    output_stream = &file_stream;
}

// Destructor
CodeGenerator::~CodeGenerator() noexcept
{
    if (file_stream.is_open())
    {
        file_stream.close();
    }
}

void CodeGenerator::write(const std::string &code, bool apply_separator)
{
    if (output_stream == nullptr)
    {
        throw CodeGenerationError("Output stream is not set");
    }

    *output_stream << code;

    if (apply_separator)
    {
        *output_stream << command_separator;
    }

    if (file_stream.is_open())
    {
        file_stream.flush();
    }
}

void CodeGenerator::writeLn(const std::string &code, bool apply_separator)
{
    write(code + "\n", apply_separator);
}

void CodeGenerator::writeSeparator()
{
    write(std::string(1, command_separator));
}

void CodeGenerator::writeLn()
{
    write("\n");
}

void CodeGenerator::set_command_separator(char separator)
{
    this->command_separator = separator;
}

void CodeGenerator::clear()
{
    if (output_stream == nullptr)
    {
        throw CodeGenerationError("Output stream is not set");
    }

    if (file_stream.is_open())
    {
        file_stream.close();
        file_stream.open(this->fname, std::ios::out | std::ios::trunc);
    }
}

void CodeGenerator::flush()
{
    if (output_stream != nullptr)
    {
        output_stream->flush();
    }
}

void CodeGenerator::ensure_separator(const AST_Node *node)
{
    // if its standalone thing like operand, function_call, array literal, array subscript...
    // write separator

    // standalone = parent == program or parent == block

    if (node->get_parent() == nullptr)
        return;

    using N = AST_Node::NodeType;

    N type = node->get_type();

    switch (type)
    {
    case N::ACCESS_MODIFIER:
    case N::CLASSDEF:
    case N::UNKNOWN:
    case N::BLOCK:
    case N::FUNCTION:
    case N::COMMENT:
    case N::ML_COMMENT:
    case N::DATATYPE:
    case N::DATATYPE_CLASS:
    case N::PROGRAM:
    case N::KEY:
    case N::CONDITION:
    case N::METHOD:
    case N::STATEMENT:
        break;

    default:
        this->writeSeparator();
        break;
    }
    // Always write a new line for clarity
    if (node->get_type() != N::COMMENT && node->get_type() != N::ML_COMMENT)
        this->writeLn();
}

void CodeGenerator::generate_code(const AST &ast)
{
    this->preamble();

    for (const auto &node : ast.get_root()->get_children_mixed())
    {
        this->generate(node);
        this->postgenerate_action();
        this->ensure_separator(node);
    }

    this->postamble();
}

std::string CodeGenerator::generate_type_annotation(const std::unordered_set<DataType> &types)
{
    // Generate type annotations for variables
    auto non_null = std::find_if(types.begin(), types.end(), [](const DataType &type)
                                 { return type.type_name != DataType::DataTypeEnum::NIL; });

    if (non_null == types.end())
    {
        return this->translate_datatypes(DataType::DataTypeEnum::NIL);
    }

    if (types.size() == 1)
    {
        return this->translate_datatypes(*non_null);
    }
    else
    {
        auto nilable = std::find_if(types.begin(), types.end(), [](const DataType &type)
                                    { return type.type_name == DataType::DataTypeEnum::NIL; });
        if (nilable != types.end())
        {
            return this->translate_datatypes(*non_null, true);
        }
        else
        {
            std::string result = "";
            for (auto it = types.begin(); it != types.end(); ++it)
            {
                if (it->type_name == DataType::DataTypeEnum::ANY)
                {
                    continue;
                }

                std::string type_str = this->translate_datatypes(*it);
                if (StrUtils::contains(result, type_str) || type_str.empty())
                {
                    continue;
                }

                result += type_str;

                if (it != types.begin())
                {
                    result += "|";
                }
            }
            if (StrUtils::ends_with(result, "|"))
            {
                result = result.substr(0, result.size() - 1);
            }

            return result;
        }
    }
}

ClassSymbolTable *CodeGenerator::get_current_class() const
{
    return this->current_class;
}

std::string CodeGenerator::get_current_indent()
{
    std::string result;
    for (size_t i = 0; i < this->indent_level; i++)
    {
        result += this->indent;
    }
    return result;
}

void CodeGenerator::increment_indent()
{
    this->indent_level++;
}

void CodeGenerator::decrement_indent()
{
    if (this->indent_level > 0)
    {
        this->indent_level--;
    }
}

void CodeGenerator::write_current_indent()
{
    this->write(this->get_current_indent());
}

void CodeGenerator::write_with_indent(const std::string &code, bool apply_separator)
{
    this->write(this->get_current_indent() + code, apply_separator);
}

void CodeGenerator::set_current_class(ClassSymbolTable *class_symbol_table)
{
    this->current_class = class_symbol_table;
}

void CodeGenerator::reset_current_class()
{
    this->current_class = nullptr;
}

bool CodeGenerator::in_class() const
{
    return this->current_class != nullptr;
}

void CodeGenerator::generate_expression_operand(const AST_Node *operand)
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

void CodeGenerator::generate_array_literal(const AST_Node *node)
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
}

void CodeGenerator::generate_dict_literal(const AST_Node *node)
{

    this->write(this->translate_literals("dict start"));
    for (size_t i = 0; i < node->get_children_count(); i++)
    {
        const AST_Node *key = node->get_child(i);
        const AST_Node *value = key->get_leftmost_child();
        this->write(key->get_value() + this->translate_operators("kv separator") + " ");
        this->generate(value);
        if (i < node->get_children_count() - 1)
        {
            this->write(", ");
        }
    }
    this->write(this->translate_literals("dict end"));
}

void CodeGenerator::generate_function_args(const AST_Node *args)
{
    // Generate code for function arguments
    for (size_t i = 0; i < args->get_children_count(); i++)
    {
        this->generate(args->get_child(i));
        if (i < args->get_children_count() - 1)
        {
            this->write(", ");
        }
    }
}

void CodeGenerator::generate_function_call(const AST_Node *node)
{

    const std::string &name = node->get_meta_or_val();
    std::string n = this->translate_identifiers(name);

    this->write(n + "(");
    this->generate_function_args(node);
    this->write(")");
}

void CodeGenerator::generate_variable_starting_construct(const AST_Node *node)
{
    // This should handle things like plain variables, object-chaining etc.

    if (node->get_type() == Node::VARIABLE && !this->is_this(node))
    {

        this->write(node->get_value());
    }
    else
    {

        this->write(this->translate_identifiers(node->get_value()));
    }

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

void CodeGenerator::generate_array_access(const AST_Node *node)
{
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

void CodeGenerator::generate_comment(const AST_Node *node)
{
    // Generate code for a comment node
    this->transpile_comment(node->get_value());
}

void CodeGenerator::generate_method_def(const AST_Node *node)
{
    this->generate_function_def(node, true);
}

void CodeGenerator::generate_func_call(const AST_Node *call)
{
    if (this->translate_built_in_functions(call))
    {
        return;
    }

    if (GlobalSymbolTable::get_instance().class_exists(call->get_value()))
    {
        // ctor call
        std::string new_op = this->translate_operators("new");
        if (!new_op.empty())
            new_op += " ";

        this->write(new_op);
    }

    this->generate_function_call(call);
}

void CodeGenerator::generate_global_stmt(const AST_Node *global_stmt)
{
    // Generate code for a global statement node
    this->write("global ");
    this->generate_function_args(global_stmt);
    this->writeSeparator();
}

void CodeGenerator::generate_return_statement(const AST_Node *node)
{
    this->write("return ");
    if (node->get_children_count() > 0)
        this->generate(node->get_rightmost_child());

    this->writeSeparator();
}

void CodeGenerator::generate_throw_statement(const AST_Node *node)
{
    this->write(this->translate_keywords("throw") + " ");
    this->generate(node->get_rightmost_child());
    this->writeSeparator();
}

void CodeGenerator::generate_statement(const AST_Node *stmt)
{
    // Generate code for a statement node
    const std::string &stmt_type = stmt->get_value();

    if (stmt_type == "global")
    {
        this->generate_global_stmt(stmt);
    }
    else if (stmt_type == "return")
    {
        this->generate_return_statement(stmt);
    }
    else if (stmt_type == "break" || stmt_type == "continue")
    {
        this->write(stmt_type, true);
    }
    else if (stmt_type == "IfStatement")
    {
        this->generate_if_statement(stmt);
    }
    else if (stmt_type == "WhileStatement")
    {
        this->generate_while_statement(stmt);
    }
    else if (stmt_type == "TryCatchFinallyStatement")
    {
        this->generate_try_catch_finally_statement(stmt);
    }
    else if (stmt_type == "Throw")
    {
        this->generate_throw_statement(stmt);
    }
    else if (stmt_type == "ForeachStatement")
    {
        this->generate_foreach_loop(stmt);
    }
    else
    {
        // Handle statements that are specific for languages
        this->generate_language_specific_statements(stmt);
    }
}

void CodeGenerator::generate(const AST_Node *node)
{
    const Node type = node->get_type();

    DEBUG("Generating node of type: " + node->type_to_string());

    switch (type)
    {
    case Node::NIL:
    case Node::BOOLEAN:
        this->write(this->translate_literals(node->get_value()));
        break;
    case Node::NUMBER:
    case Node::STRING:
        this->write(node->get_value());
        break;

    case Node::ARRAY_ACCESS:
    case Node::VARIABLE:
        this->generate_var_construct(node);
        break;

    case Node::ASSIGN:
        this->generate_assign(node);
        break;

    case Node::FUNCTION:
        this->generate_function_def(node);
        break;

    case Node::FUNCTION_PARAMS:
        this->generate_function_params(node);
        break;

    case Node::IDENTIFIER:
        this->write(this->translate_identifiers(node->get_value()));
        // this->write(node->get_value());
        break;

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
        this->generate_dict_literal(node);
        break;

    case Node::CLASSDEF:
        this->generate_class_def(node);
        break;

    case Node::ACCESS_MODIFIER:
        this->generate_access_mod(node);
        break;

    case Node::METHOD:
        this->generate_method_def(node);
        break;

    case Node::BLOCK:
        this->generate_block(node);
        break;

    case Node::FUNCTION_CALL:
        this->generate_func_call(node);
        break;

    case Node::STATEMENT:
        this->generate_statement(node);
        break;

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
