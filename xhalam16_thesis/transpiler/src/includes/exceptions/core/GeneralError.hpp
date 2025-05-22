/**
 * @file GeneralError.hpp
 * @brief Header file for the GeneralError class along with ErrorCode enum
 *
 * @author Marek Halamka (xhalam16)
 * @date May 2025
 */

#pragma once
#include <exception>
#include <string>

/**
 * @enum ErrorCode
 *
 * @brief Enumeration of error codes for the transpiler
 */
enum class ErrorCode
{
    PREPROCESSOR = 10,                     // 10
    LEXER = PREPROCESSOR + 10,             // 20
    SYNTAX = LEXER + 10,                   // 30
    SYNTAX_INDENT = SYNTAX + 1,            // 31
    SEMANTIC = SYNTAX + 10,                // 40
    SEMANTIC_NAME = SEMANTIC + 1,          // 41
    SEMANTIC_TYPE = SEMANTIC + 2,          // 42
    SEMANTIC_VALUE = SEMANTIC + 3,         // 43
    SEMANTIC_ARGUMENT = SEMANTIC + 4,      // 44
    SEMANTIC_ENCAPSULATION = SEMANTIC + 5, // 45
    SEMANTIC_REDEFINITION = SEMANTIC + 6,  // 46
    SEMANTIC_RETURNS = SEMANTIC + 7,       // 47
    CODE_GENERATION = SEMANTIC + 10,       // 50
    GENERAL = 99,                          // 99
    INTERNAL = 100,                        // 100
};

/**
 * @class GeneralError
 *
 * @brief Class representing a general error that can occur during transpilation
 *
 * @details This class extends std::exception and provides a custom error message and error code.
 */
class GeneralError : public std::exception
{
protected:
    /**
     * @brief Error message
     */
    std::string msg;

    /**
     * @brief Error code
     */
    ErrorCode code;

public:
    /**
     * @brief Constructor for GeneralError
     *
     * @param message The error message
     * @param error_code The error code (default is GENERAL)
     */
    explicit GeneralError(const std::string &message, ErrorCode error_code = ErrorCode::GENERAL);

    /**
     * @brief Override the what() function to return the error message
     *
     * @return The error message
     */
    virtual const char *what() const noexcept override;

    /**
     * @brief Get the error code
     *
     * @return The error code
     */
    ErrorCode get_code() const noexcept;

    /**
     * @brief Destructor for GeneralError
     */
    virtual ~GeneralError() noexcept override = default;
};
