#pragma once

#include "core/CodeGenerator.hpp"
#include "utils/Utility.hpp"

class CodeGenStrategy
{

public:
    virtual CodeGenerator *get_code_generator(const std::string &output_file) abstract;

    virtual ~CodeGenStrategy() noexcept = default;
};
