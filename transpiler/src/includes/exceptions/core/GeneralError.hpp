#pragma once
#include <exception>
#include <string>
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

class GeneralError : public std::exception
{
protected:
    std::string msg;

    ErrorCode code;

public:
    explicit GeneralError(const std::string &message, ErrorCode error_code = ErrorCode::GENERAL);

    virtual const char *what() const noexcept override;

    ErrorCode get_code() const noexcept;
};
