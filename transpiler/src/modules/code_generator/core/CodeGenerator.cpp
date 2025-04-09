#include "code_generator/core/CodeGenerator.hpp"

CodeGenerator::CodeGenerator(char separator) : output_stream(nullptr), command_separator(separator)
{
}

CodeGenerator::CodeGenerator(std::ostream &output, char separator) : output_stream(&output), command_separator(separator)
{
}

CodeGenerator::CodeGenerator(const std::string &output_file, char separator) : output_stream(nullptr), file_stream(output_file), command_separator(separator), fname(output_file)
{
    if (!file_stream.is_open())
    {
        throw std::runtime_error("Could not open file: " + output_file);
    }

    output_stream = &file_stream;
}

CodeGenerator::~CodeGenerator()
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
        throw std::runtime_error("Output stream is not set");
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
        throw std::runtime_error("Output stream is not set");
    }

    // if (file_stream.is_open())
    // {
    //     file_stream.close();
    //     file_stream.open(this->fname, std::ios::out | std::ios::trunc);
    // }
}

void CodeGenerator::flush()
{
    if (output_stream != nullptr)
    {
        output_stream->flush();
    }
}

void CodeGenerator::generate_code(const AST &ast)
{
    this->preamble();

    for (const auto &node : ast.get_root()->get_children_mixed())
    {
        this->generate(node);
        this->postgenerate_action();
    }

    this->postamble();
}

std::string CodeGenerator::generate_type_annotation(const std::unordered_set<DataType> &types)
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

ClassSymbolTable *CodeGenerator::get_current_class() const
{
    return this->current_class;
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

    const std::string &name = node->get_value();
    std::string n = this->translate_identifiers(name);

    this->write(n + "(");
    this->generate_function_args(node);
    this->write(")");
}

void CodeGenerator::generate_variable_starting_construct(const AST_Node *node)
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

void CodeGenerator::generate_array_access(const AST_Node *node)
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

void CodeGenerator::generate_comment(const AST_Node *node)
{
    // Generate code for a comment node
    this->transpile_comment(node->get_value());
}
