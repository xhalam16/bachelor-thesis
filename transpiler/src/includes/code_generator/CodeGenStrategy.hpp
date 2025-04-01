#pragma once

#include "core/CodeGenerator.hpp"

class CodeGenStrategy
{
public:
    virtual CodeGenerator *get_code_generator(const std::string &output_file) = 0;

    virtual ~CodeGenStrategy() noexcept = default;
};
