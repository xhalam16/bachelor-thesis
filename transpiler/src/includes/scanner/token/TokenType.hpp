/**
 * @file TokenType.hpp
 * @brief Header file containing enumerations for token types in PHP and Python
 *
 * @author Marek Halamka (xhalam16)
 * @date December 2024
 */

#pragma once
#include <string>

/**
 * @enum PHPTokenType
 *
 * @brief Enumeration of token types for PHP
 */
enum class PHPTokenType
{
    T_DOLLAR,     // variable
    T_IDENTIFIER, // identifier (function name, class name, etc)

    // Keywords
    T_IF,
    T_ELSE,
    T_ELSEIF,
    T_WHILE,
    T_FOR,
    T_FOREACH,
    T_BREAK,
    T_CONTINUE,
    T_RETURN,
    T_FUNCTION,
    T_CLASS,
    T_EXTENDS,
    T_PUBLIC,
    T_PRIVATE,
    T_PROTECTED,
    T_TRY,
    T_CATCH,
    T_FINALLY,
    T_THROW,
    T_NEW,
    T_GLOBAL,
    T_STATIC,
    T_AS,
    T_ARRAY_KW,
    T_ECHO,

    // literals
    T_TRUE,
    T_FALSE,
    T_NULL,
    T_INTEGER,
    T_FLOAT,
    T_STRING,

    // Operators
    T_PLUS,             // +
    T_MINUS,            // -
    T_STAR,             // *
    T_SLASH,            // /
    T_PERCENT,          // %
    T_INCREMENT,        // ++
    T_DECREMENT,        // --
    T_COALESC,          // ??
    T_DOT,              // .
    T_ARROW,            // ->
    T_EQUAL,            // ==
    T_NOT_EQUAL,        // !=
    T_TRIPLE_EQUAL,     // ===
    T_NOT_TRIPLE_EQUAL, // !==
    T_GREATER,          // >
    T_LESS,             // <
    T_GREATER_EQUAL,    // >=
    T_LESS_EQUAL,       // <=

    // Relational
    T_AND,         // &&
    T_OR,          // ||
    T_NOT,         // !
    T_BITWISE_OR,  // |
    T_BITWISE_AND, // &

    // assignment
    T_ASSIGN,       // =
    T_PLUS_ASSIGN,  // +=
    T_MINUS_ASSIGN, // -=
    T_STAR_ASSIGN,  // *=
    T_SLASH_ASSIGN, // /=

    // Comments
    T_COMMENT,           // # or //
    T_MULTILINE_COMMENT, // /* */

    // Others
    T_LPAREN, // (
    T_LBRACKET,
    T_LBRACE, // {
    T_RPAREN, // )
    T_RBRACE,
    T_RBRACKET,
    T_COMMA,     // ,
    T_EQ_ARROW,  // =>
    T_COLON,     // :
    T_SEMICOLON, // ;

    // Special
    T_EOF, // End of file
    T_EOL, // End of line

    T_DTYPE_INT,
    T_DTYPE_FLOAT,
    T_DTYPE_STRING,
    T_DTYPE_BOOL,
    T_DTYPE_VOID,
    T_NULLABLE,

    T_UNKNOWN, // Unknown token => Lexer error

    // UNUSED (For now -- we have to ensure that it compiles)
    T_INDENT,
    T_DEDENT,

};

/**
 * @enum PythonTokenType
 *
 * @brief Enumeration of token types for Python
 */
enum class PythonTokenType
{

    T_IDENTIFIER,
    T_IF,
    T_ELSE,
    T_ELSEIF,
    T_WHILE,
    T_FOR,
    T_PASS,

    T_BREAK,
    T_CONTINUE,
    T_RETURN,

    T_DEF,
    T_CLASS,

    T_TRY,
    T_EXCEPT,
    T_FINALLY,
    T_RAISE,
    T_GLOBAL,

    T_TRUE,
    T_FALSE,
    T_NULL,
    T_INTEGER,
    T_FLOAT,
    T_STRING,

    T_PLUS,          // +
    T_MINUS,         // -
    T_STAR,          // *
    T_SLASH,         // /
    T_DOUBLE_SLASH,  // //
    T_DOT,           // .
    T_EQUAL,         // ==
    T_NOT_EQUAL,     // !=
    T_GREATER,       // >
    T_LESS,          // <
    T_GREATER_EQUAL, // >=
    T_LESS_EQUAL,    // <=

    T_AND,         // and
    T_OR,          // or
    T_BITWISE_OR,  // |
    T_BITWISE_AND, // &
    T_NOT,         // !

    T_ASSIGN,              // =
    T_WALRUS,              // :=
    T_PLUS_ASSIGN,         // +=
    T_MINUS_ASSIGN,        // -=
    T_STAR_ASSIGN,         // *=
    T_SLASH_ASSIGN,        // /=
    T_DOUBLE_SLASH_ASSIGN, // //=

    T_LPAREN, // (
    T_LBRACKET,
    T_LBRACE, // {
    T_RPAREN, // )
    T_RBRACE,
    T_RBRACKET,
    T_COMMA, // ,
    T_COLON, // :
    T_ARROW, // ->
    T_AS,    // as
    T_IN,    // in

    T_EOF,
    T_EOL,
    T_INDENT,
    T_DEDENT,

    T_DTYPE_INT,
    T_DTYPE_FLOAT,
    T_DTYPE_STRING,
    T_DTYPE_BOOL,
    T_DTYPE_OPTIONAL,
    T_DTYPE_LIST,

    T_DTYPE_DICT,

    T_COMMENT, // #....
    T_UNKNOWN, // Unknown token => Lexer error

    // UNUSED (For now -- we have to ensure that it compiles)
    T_DOLLAR,
    T_ARRAY_KW,
    T_ECHO,
    T_SEMICOLON,
    T_MULTILINE_COMMENT, // /* */

};

inline std::string token_type_to_string(PHPTokenType type)
{
    switch (type)
    {
    case PHPTokenType::T_DOLLAR:
        return "T_DOLLAR";
    case PHPTokenType::T_IDENTIFIER:
        return "T_IDENTIFIER";
    case PHPTokenType::T_IF:
        return "T_IF";
    case PHPTokenType::T_ELSE:
        return "T_ELSE";
    case PHPTokenType::T_ELSEIF:
        return "T_ELSEIF";
    case PHPTokenType::T_WHILE:
        return "T_WHILE";
    case PHPTokenType::T_FOR:
        return "T_FOR";
    case PHPTokenType::T_FOREACH:
        return "T_FOREACH";
    case PHPTokenType::T_BREAK:
        return "T_BREAK";
    case PHPTokenType::T_CONTINUE:
        return "T_CONTINUE";
    case PHPTokenType::T_RETURN:
        return "T_RETURN";
    case PHPTokenType::T_FUNCTION:
        return "T_FUNCTION";
    case PHPTokenType::T_CLASS:
        return "T_CLASS";
    case PHPTokenType::T_EXTENDS:
        return "T_EXTENDS";
    case PHPTokenType::T_PUBLIC:
        return "T_PUBLIC";
    case PHPTokenType::T_PRIVATE:
        return "T_PRIVATE";
    case PHPTokenType::T_PROTECTED:
        return "T_PROTECTED";
    case PHPTokenType::T_TRY:
        return "T_TRY";
    case PHPTokenType::T_CATCH:
        return "T_CATCH";
    case PHPTokenType::T_FINALLY:
        return "T_FINALLY";
    case PHPTokenType::T_THROW:
        return "T_THROW";
    case PHPTokenType::T_NEW:
        return "T_NEW";
    case PHPTokenType::T_GLOBAL:
        return "T_GLOBAL";
    case PHPTokenType::T_STATIC:
        return "T_STATIC";
    case PHPTokenType::T_TRUE:
        return "T_TRUE";
    case PHPTokenType::T_FALSE:
        return "T_FALSE";
    case PHPTokenType::T_NULL:
        return "T_NULL";
    case PHPTokenType::T_INTEGER:
        return "T_INTEGER";
    case PHPTokenType::T_FLOAT:
        return "T_FLOAT";
    case PHPTokenType::T_STRING:
        return "T_STRING";
    case PHPTokenType::T_PLUS:
        return "T_PLUS";
    case PHPTokenType::T_MINUS:
        return "T_MINUS";
    case PHPTokenType::T_STAR:
        return "T_STAR";
    case PHPTokenType::T_SLASH:
        return "T_SLASH";
    case PHPTokenType::T_PERCENT:
        return "T_PERCENT";
    case PHPTokenType::T_INCREMENT:
        return "T_INCREMENT";
    case PHPTokenType::T_DECREMENT:
        return "T_DECREMENT";
    case PHPTokenType::T_COALESC:
        return "T_COALESC";
    case PHPTokenType::T_DOT:
        return "T_DOT";
    case PHPTokenType::T_ARROW:
        return "T_ARROW";
    case PHPTokenType::T_EQUAL:
        return "T_EQUAL";
    case PHPTokenType::T_NOT_EQUAL:
        return "T_NOT_EQUAL";
    case PHPTokenType::T_TRIPLE_EQUAL:
        return "T_TRIPLE_EQUAL";
    case PHPTokenType::T_NOT_TRIPLE_EQUAL:
        return "T_NOT_TRIPLE_EQUAL";
    case PHPTokenType::T_GREATER:
        return "T_GREATER";
    case PHPTokenType::T_LESS:
        return "T_LESS";
    case PHPTokenType::T_GREATER_EQUAL:
        return "T_GREATER_EQUAL";
    case PHPTokenType::T_LESS_EQUAL:
        return "T_LESS_EQUAL";
    case PHPTokenType::T_AND:
        return "T_AND";
    case PHPTokenType::T_OR:
        return "T_OR";
    case PHPTokenType::T_NOT:
        return "T_NOT";
    case PHPTokenType::T_ASSIGN:
        return "T_ASSIGN";
    case PHPTokenType::T_PLUS_ASSIGN:
        return "T_PLUS_ASSIGN";
    case PHPTokenType::T_MINUS_ASSIGN:
        return "T_MINUS_ASSIGN";
    case PHPTokenType::T_STAR_ASSIGN:
        return "T_STAR_ASSIGN";
    case PHPTokenType::T_SLASH_ASSIGN:
        return "T_SLASH_ASSIGN";
    case PHPTokenType::T_COMMENT:
        return "T_COMMENT";
    case PHPTokenType::T_MULTILINE_COMMENT:
        return "T_MULTILINE_COMMENT";
    case PHPTokenType::T_LPAREN:
        return "T_LPAREN";
    case PHPTokenType::T_LBRACKET:

        return "T_LBRACKET";
    case PHPTokenType::T_LBRACE:
        return "T_LBRACE";
    case PHPTokenType::T_RPAREN:
        return "T_RPAREN";
    case PHPTokenType::T_RBRACE:
        return "T_RBRACE";
    case PHPTokenType::T_RBRACKET:
        return "T_RBRACKET";
    case PHPTokenType::T_COMMA:
        return "T_COMMA";
    case PHPTokenType::T_EQ_ARROW:
        return "T_EQ_ARROW";
    case PHPTokenType::T_COLON:
        return "T_COLON";
    case PHPTokenType::T_SEMICOLON:
        return "T_SEMICOLON";
    case PHPTokenType::T_EOF:
        return "T_EOF";
    case PHPTokenType::T_EOL:
        return "T_EOL";
    case PHPTokenType::T_UNKNOWN:
        return "T_UNKNOWN";
    case PHPTokenType::T_AS:
        return "T_AS";
    case PHPTokenType::T_ARRAY_KW:
        return "T_ARRAY";
    case PHPTokenType::T_DTYPE_INT:
        return "T_DTYPE_INT";
    case PHPTokenType::T_DTYPE_FLOAT:
        return "T_DTYPE_FLOAT";
    case PHPTokenType::T_DTYPE_STRING:
        return "T_DTYPE_STRING";
    case PHPTokenType::T_DTYPE_BOOL:
        return "T_DTYPE_BOOL";
    case PHPTokenType::T_NULLABLE:
        return "T_NULLABLE";
    case PHPTokenType::T_DTYPE_VOID:
        return "T_DTYPE_VOID";

    case PHPTokenType::T_ECHO:
        return "T_ECHO";

    case PHPTokenType::T_BITWISE_OR:
        return "T_BITWISE_OR";

    case PHPTokenType::T_BITWISE_AND:
        return "T_BITWISE_AND";

    default:
        return "Unknown token";
    }
}

inline std::string token_type_to_string(PythonTokenType type)
{
    switch (type)
    {
    case PythonTokenType::T_IDENTIFIER:
        return "T_IDENTIFIER";
    case PythonTokenType::T_IF:
        return "T_IF";
    case PythonTokenType::T_ELSE:
        return "T_ELSE";
    case PythonTokenType::T_ELSEIF:
        return "T_ELSEIF";
    case PythonTokenType::T_WHILE:
        return "T_WHILE";
    case PythonTokenType::T_FOR:
        return "T_FOR";
    case PythonTokenType::T_BREAK:
        return "T_BREAK";
    case PythonTokenType::T_CONTINUE:
        return "T_CONTINUE";
    case PythonTokenType::T_RETURN:
        return "T_RETURN";
    case PythonTokenType::T_DEF:
        return "T_DEF";
    case PythonTokenType::T_CLASS:
        return "T_CLASS";
    case PythonTokenType::T_TRY:
        return "T_TRY";
    case PythonTokenType::T_EXCEPT:
        return "T_EXCEPT";
    case PythonTokenType::T_FINALLY:
        return "T_FINALLY";
    case PythonTokenType::T_RAISE:
        return "T_RAISE";
    case PythonTokenType::T_GLOBAL:
        return "T_GLOBAL";
    case PythonTokenType::T_TRUE:
        return "T_TRUE";
    case PythonTokenType::T_FALSE:
        return "T_FALSE";
    case PythonTokenType::T_NULL:
        return "T_NONE";
    case PythonTokenType::T_INTEGER:
        return "T_INTEGER";
    case PythonTokenType::T_FLOAT:
        return "T_FLOAT";
    case PythonTokenType::T_STRING:
        return "T_STRING";
    case PythonTokenType::T_PLUS:
        return "T_PLUS";
    case PythonTokenType::T_MINUS:
        return "T_MINUS";
    case PythonTokenType::T_STAR:
        return "T_STAR";
    case PythonTokenType::T_SLASH:
        return "T_SLASH";
    case PythonTokenType::T_DOT:
        return "T_DOT";
    case PythonTokenType::T_EQUAL:
        return "T_EQUAL";
    case PythonTokenType::T_NOT_EQUAL:
        return "T_NOT_EQUAL";
    case PythonTokenType::T_GREATER:
        return "T_GREATER";
    case PythonTokenType::T_LESS:
        return "T_LESS";
    case PythonTokenType::T_GREATER_EQUAL:
        return "T_GREATER_EQUAL";
    case PythonTokenType::T_LESS_EQUAL:
        return "T_LESS_EQUAL";
    case PythonTokenType::T_AND:
        return "T_AND";
    case PythonTokenType::T_OR:

        return "T_OR";
    case PythonTokenType::T_NOT:
        return "T_NOT";
    case PythonTokenType::T_ASSIGN:
        return "T_ASSIGN";
    case PythonTokenType::T_PLUS_ASSIGN:
        return "T_PLUS_ASSIGN";
    case PythonTokenType::T_MINUS_ASSIGN:
        return "T_MINUS_ASSIGN";
    case PythonTokenType::T_STAR_ASSIGN:
        return "T_STAR_ASSIGN";
    case PythonTokenType::T_SLASH_ASSIGN:
        return "T_SLASH_ASSIGN";
    case PythonTokenType::T_LPAREN:
        return "T_LPAREN";
    case PythonTokenType::T_LBRACKET:
        return "T_LBRACKET";

    case PythonTokenType::T_LBRACE:
        return "T_LBRACE";

    case PythonTokenType::T_RPAREN:
        return "T_RPAREN";
    case PythonTokenType::T_RBRACE:
        return "T_RBRACE";
    case PythonTokenType::T_RBRACKET:
        return "T_RBRACKET";
    case PythonTokenType::T_COMMA:
        return "T_COMMA";
    case PythonTokenType::T_COLON:
        return "T_COLON";

    case PythonTokenType::T_ARROW:
        return "T_ARROW";
    case PythonTokenType::T_EOF:
        return "T_EOF";
    case PythonTokenType::T_EOL:
        return "T_EOL";
    case PythonTokenType::T_INDENT:
        return "T_INDENT";

    case PythonTokenType::T_DEDENT:
        return "T_DEDENT";

    case PythonTokenType::T_DTYPE_INT:
        return "T_DTYPE_INT";
    case PythonTokenType::T_DTYPE_FLOAT:
        return "T_DTYPE_FLOAT";
    case PythonTokenType::T_DTYPE_STRING:
        return "T_DTYPE_STRING";
    case PythonTokenType::T_DTYPE_BOOL:
        return "T_DTYPE_BOOL";
    case PythonTokenType::T_DTYPE_OPTIONAL:
        return "T_DTYPE_OPTIONAL";

    case PythonTokenType::T_DTYPE_LIST:
        return "T_DTYPE_LIST";

    case PythonTokenType::T_DTYPE_DICT:
        return "T_DTYPE_DICT";

    case PythonTokenType::T_UNKNOWN:
        return "T_UNKNOWN";

    case PythonTokenType::T_PASS:
        return "T_PASS";

    case PythonTokenType::T_WALRUS:
        return "T_WALRUS";

    case PythonTokenType::T_AS:
        return "T_AS";

    case PythonTokenType::T_DOUBLE_SLASH:
        return "T_DOUBLE_SLASH";

    case PythonTokenType::T_DOUBLE_SLASH_ASSIGN:
        return "T_DOUBLE_SLASH_ASSIGN";

    case PythonTokenType::T_BITWISE_OR:
        return "T_BITWISE_OR";

    case PythonTokenType::T_BITWISE_AND:
        return "T_BITWISE_AND";
    case PythonTokenType::T_IN:
        return "T_IN";

    case PythonTokenType::T_COMMENT:
        return "T_COMMENT";

    default:
        return "Unknown token";
    }
}
