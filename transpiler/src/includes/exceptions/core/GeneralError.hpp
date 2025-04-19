#pragma once
#include <exception>
#include <string>
enum class ErrorCode
{
    PREPROCESSOR = 10,
    LEXER = PREPROCESSOR + 10,
    SYNTAX = LEXER + 10,
    SYNTAX_INDENT = SYNTAX + 1,
    SEMANTIC = SYNTAX + 10,
    SEMANTIC_NAME = SEMANTIC + 1,
    SEMANTIC_TYPE = SEMANTIC + 2,
    SEMANTIC_VALUE = SEMANTIC + 3,
    SEMANTIC_ARGUMENT = SEMANTIC + 4,
    SEMANTIC_ENCAPSULATION = SEMANTIC + 5,
    SEMANTIC_REDEFINITION = SEMANTIC + 6,
    CODE_GENERATION = SEMANTIC + 10,
    GENERAL = 99,
    INTERNAL = 100,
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
