#pragma once
#include "parser/ast/AST.hpp"
#include <ostream>
#include <fstream>
#include <regex>

class CodeGenerator
{
private:
    std::ostream *output_stream; // This is where the write operations are performed

    std::ofstream file_stream; // Stores the file stream if the output is a file

    std::string fname;

    char command_separator;

protected:
    using Node = AST_Node::NodeType;

    void write(const std::string &code, bool apply_separator = false);

    void writeLn(const std::string &code, bool apply_separator = false);

    void writeLn();

    void writeSeparator();

    void clear();

public:
    explicit CodeGenerator(char separator);

    CodeGenerator(std::ostream &output, char separator);

    CodeGenerator(const std::string &output_file, char separator);

    virtual void generate_code(const AST &) = 0;

    void set_command_separator(char separator);

    virtual ~CodeGenerator();
};
