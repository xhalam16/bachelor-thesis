/**
 * @file CodeGenStrategy.hpp
 * @brief Header file for the CodeGenStrategy interface
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#pragma once

#include "core/CodeGenerator.hpp"
#include "utils/Utility.hpp"

/**
 * @interface CodeGenStrategy
 * @brief Interface for code generation strategies
 * @note Defines specific strategy methods for generating code that are language-specific
 */
class CodeGenStrategy
{

public:
    /**
     * @brief Provides the code generator that will be used for code generation
     * @param output_file The name of the output file
     *
     * @return Pointer to the code generator, as a base class
     * @note abstract
     */
    virtual CodeGenerator *get_code_generator(const std::string &output_file) abstract;

    /**
     * @brief Destructor for the CodeGenStrategy interface
     * @note defaulted, virtual
     */
    virtual ~CodeGenStrategy() noexcept = default;
};

// ************** END OF CLASS CodeGenStrategy **************//
