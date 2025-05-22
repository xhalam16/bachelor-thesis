/**
 * @file Expcetions.cpp
 * @brief Implementation of the Expcetions class
 * @see Expcetions.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#include "exceptions/Exceptions.hpp"

PreprocessorError::PreprocessorError(const std::string &message)
    : GeneralError("PreprocessorError: " + message, ErrorCode::PREPROCESSOR)
{
}

LexerError::LexerError(const std::string &message)
    : GeneralError("LexerError: " + message, ErrorCode::LEXER)
{
}

SyntaxError::SyntaxError(const std::string &message)
    : GeneralError("SyntaxError: " + message, ErrorCode::SYNTAX)
{
}

IndentationError::IndentationError(const std::string &message)
    : SyntaxError("IndentationError: " + message)
{
}

SemanticError::SemanticError(const std::string &message, ErrorCode error_code)
    : GeneralError("SemanticError: " + message, error_code)
{
}

NameError::NameError(const std::string &message)
    : SemanticError("NameError: " + message, ErrorCode::SEMANTIC_NAME)
{
}

TypeError::TypeError(const std::string &message)
    : SemanticError("TypeError: " + message, ErrorCode::SEMANTIC_TYPE)
{
}

ValueError::ValueError(const std::string &message)
    : SemanticError("ValueError: " + message, ErrorCode::SEMANTIC_VALUE)
{
}

ArgumentError::ArgumentError(const std::string &message)
    : SemanticError("ArgumentError: " + message, ErrorCode::SEMANTIC_ARGUMENT)
{
}

EncapsulationError::EncapsulationError(const std::string &message)
    : SemanticError("EncapsulationError: " + message, ErrorCode::SEMANTIC_ENCAPSULATION)
{
}

RedefinitionError::RedefinitionError(const std::string &message)
    : SemanticError("RedefinitionError: " + message, ErrorCode::SEMANTIC_REDEFINITION)
{
}

ReturnError::ReturnError(const std::string &message)
    : SemanticError("ReturnError: " + message, ErrorCode::SEMANTIC_RETURNS)
{
}

CodeGenerationError::CodeGenerationError(const std::string &message)
    : GeneralError("CodeGenerationError: " + message, ErrorCode::CODE_GENERATION)
{
}
