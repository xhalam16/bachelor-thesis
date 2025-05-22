/**
 * @file ParsingStrategy.hpp
 * @brief Header file for the ParsingStrategy interface
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include "parser/grammar/Grammar.hpp"
#include "parser/grammar/PrecedenceTable.hpp"
#include "utils/Utility.hpp"

/**
 * @interface ParsingStrategy
 * @brief Interface for parsing strategy specific operations
 * @note Defines specific strategy methods for performing syntax analysis that are language-specific
 */
class ParsingStrategy
{
public:
    virtual const Grammar get_parsing_grammar() const abstract;

    virtual const Grammar get_expression_grammar() const abstract;

    virtual const PrecedenceTable get_precedence_table() const abstract;

    virtual const std::string get_expression_end_marker() const abstract;

    virtual ~ParsingStrategy() noexcept = default;
};
