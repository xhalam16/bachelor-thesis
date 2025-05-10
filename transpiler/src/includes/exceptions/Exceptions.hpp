#pragma once
#include "core/GeneralError.hpp"

class PreprocessorError : public GeneralError
{
public:
    explicit PreprocessorError(const std::string &message);
};

class LexerError : public GeneralError
{
public:
    explicit LexerError(const std::string &message);
};

class SyntaxError : public GeneralError
{
public:
    explicit SyntaxError(const std::string &message);
};

class IndentationError : public SyntaxError
{
public:
    explicit IndentationError(const std::string &message);
};

class SemanticError : public GeneralError
{
public:
    explicit SemanticError(const std::string &message, ErrorCode error_code = ErrorCode::SEMANTIC);
};

class NameError : public SemanticError
{
public:
    explicit NameError(const std::string &message);
};

class TypeError : public SemanticError
{
public:
    explicit TypeError(const std::string &message);
};

class ValueError : public SemanticError
{
public:
    explicit ValueError(const std::string &message);
};

class ArgumentError : public SemanticError
{
public:
    explicit ArgumentError(const std::string &message);
};

class EncapsulationError : public SemanticError
{
public:
    explicit EncapsulationError(const std::string &message);
};

class RedefinitionError : public SemanticError
{
public:
    explicit RedefinitionError(const std::string &message);
};

class ReturnError : public SemanticError
{
public:
    explicit ReturnError(const std::string &message);
};

class CodeGenerationError : public GeneralError
{
public:
    explicit CodeGenerationError(const std::string &message);
};
