/**
 * @file LexAnalysisStrategy.hpp
 * @brief Header file for the LexAnalysisStrategy interface
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include "scanner/token/TokenRegexMapping.hpp"
#include "utils/Utility.hpp"

/**
 * @interface LexAnalysisStrategy
 * @brief Interface for lex analysis strategy specific operations
 * @note Defines specific strategy methods for performing lexical analysis that are language-specific
 */
template <typename TokenType>
class LexAnalysisStrategy
{
public:
    virtual const TokenRegexMappingType<TokenType> get_regex_mapping() const abstract;

    virtual bool handle_indentation() const abstract;

    virtual void change_token_type(TokenType &type, TokenType peek) const abstract;

    virtual ~LexAnalysisStrategy() noexcept = default;
};
