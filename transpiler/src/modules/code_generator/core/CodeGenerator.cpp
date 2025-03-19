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

    if (file_stream.is_open())
    {
        file_stream.close();
        file_stream.open(this->fname, std::ios::out | std::ios::trunc);
    }
}
