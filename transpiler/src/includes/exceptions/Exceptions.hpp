/**
 * @file Exceptions.hpp
 * @brief Header file that defines all exception classes used in the transpiler
 *
 * @author Marek Halamka (xhalam16)
 * @date May 2025
 */

#pragma once
#include "core/GeneralError.hpp"

/**
 * @class PreprocessorError
 * @extends GeneralError
 *
 * @brief Class representing an error that occurs during the preprocessing stage
 *
 * @details This class extends GeneralError and provides a custom error message.
 */
class PreprocessorError : public GeneralError
{
public:
    /**
     * @brief Constructor for PreprocessorError
     *
     * @param message The error message to be displayed
     */
    explicit PreprocessorError(const std::string &message);
};

/**
 * @class LexerError
 * @extends GeneralError
 *
 * @brief Class representing an error that occurs during the lexical analysis stage
 *
 * @details This class extends GeneralError and provides a custom error message.
 */
class LexerError : public GeneralError
{
public:
    /**
     * @brief Constructor for LexerError
     *
     * @param message The error message to be displayed
     */
    explicit LexerError(const std::string &message);
};

/**
 * @class SyntaxError
 * @extends GeneralError
 *
 * @brief Class representing a syntax error that occurs during parsing
 *
 * @details This class extends GeneralError and provides a custom error message.
 */
class SyntaxError : public GeneralError
{
public:
    /**
     * @brief Constructor for SyntaxError
     *
     * @param message The error message to be displayed
     */
    explicit SyntaxError(const std::string &message);
};

/**
 * @class IndentationError
 * @extends SyntaxError
 *
 * @brief Class representing an indentation error that occurs during parsing
 *
 * @details This expcetion is more specific than SyntaxError and is used to indicate
 *         that the indentation of the code is incorrect.
 */
class IndentationError : public SyntaxError
{
public:
    /**
     * @brief Constructor for IndentationError
     *
     * @param message The error message to be displayed
     */
    explicit IndentationError(const std::string &message);
};

/**
 * @class SemanticError
 * @extends GeneralError
 *
 * @brief Class representing a semantic error that occurs during semantic analysis
 *
 * @details This class extends GeneralError and provides a custom error message.
 */
class SemanticError : public GeneralError
{
public:
    /**
     * @brief Constructor for SemanticError
     *
     * @param message The error message to be displayed
     * @param error_code The error code (default is SEMANTIC)
     */
    explicit SemanticError(const std::string &message, ErrorCode error_code = ErrorCode::SEMANTIC);
};

/**
 * @class NameError
 * @extends SemanticError
 *
 * @brief Class representing a name error that occurs during semantic analysis
 *
 * @details This class specifies semantic error related to undefined variables or functions.
 */
class NameError : public SemanticError
{
public:
    /**
     * @brief Constructor for NameError
     *
     * @param message The error message to be displayed
     */
    explicit NameError(const std::string &message);
};

/**
 * @class TypeError
 * @extends SemanticError
 *
 * @brief Class representing a type error that occurs during semantic analysis
 *
 * @details This class specifies semantic error related to type mismatches.
 */
class TypeError : public SemanticError
{
public:
    /**
     * @brief Constructor for TypeError
     *
     * @param message The error message to be displayed
     */
    explicit TypeError(const std::string &message);
};

/**
 * @class ValueError
 * @extends SemanticError
 *
 * @brief Class representing a value error that occurs during semantic analysis
 *
 * @details This class specifies semantic error related to invalid values.
 */
class ValueError : public SemanticError
{
public:
    /**
     * @brief Constructor for ValueError
     *
     * @param message The error message to be displayed
     */
    explicit ValueError(const std::string &message);
};

/**
 * @class ArgumentError
 * @extends SemanticError
 *
 * @brief Class representing an argument error that occurs during semantic analysis
 *
 * @details This class specifies semantic error related to invalid arguments.
 */
class ArgumentError : public SemanticError
{
public:
    /**
     * @brief Constructor for ArgumentError
     *
     * @param message The error message to be displayed
     */
    explicit ArgumentError(const std::string &message);
};

/**
 * @class EncapsulationError
 * @extends SemanticError
 *
 * @brief Class representing an encapsulation error that occurs during semantic analysis
 *
 * @details This class specifies semantic error related to encapsulation violations.
 */
class EncapsulationError : public SemanticError
{
public:
    /**
     * @brief Constructor for EncapsulationError
     *
     * @param message The error message to be displayed
     */
    explicit EncapsulationError(const std::string &message);
};

/**
 * @class RedefinitionError
 * @extends SemanticError
 *
 * @brief Class representing a redefinition error that occurs during semantic analysis
 *
 * @details This class specifies semantic error related to redefinition of variables or functions.
 */
class RedefinitionError : public SemanticError
{
public:
    /**
     * @brief Constructor for RedefinitionError
     *
     * @param message The error message to be displayed
     */
    explicit RedefinitionError(const std::string &message);
};

/**
 * @class ReturnError
 * @extends SemanticError
 *
 * @brief Class representing a return error that occurs during semantic analysis
 *
 * @details This class specifies semantic error related to missing/extra return statements.
 */
class ReturnError : public SemanticError
{
public:
    /**
     * @brief Constructor for ReturnError
     *
     * @param message The error message to be displayed
     */
    explicit ReturnError(const std::string &message);
};

/**
 * @class CodeGenerationError
 * @extends GeneralError
 *
 * @brief Class representing a code generation error that occurs during code generation
 *
 * @details This class extends GeneralError and provides a custom error message.
 */
class CodeGenerationError : public GeneralError
{
public:
    /**
     * @brief Constructor for CodeGenerationError
     *
     * @param message The error message to be displayed
     */
    explicit CodeGenerationError(const std::string &message);
};
