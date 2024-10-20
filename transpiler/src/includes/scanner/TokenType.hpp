#pragma once
#include <string>
enum TokenType
{
    T_VARIABLE,   // variable
    T_IDENTIFIER, // identifier (function name, class name, etc)

    // Keywords
    T_IF,
    T_ELSE,
    T_ELSEIF,
    T_WHILE,
    T_FOR,
    T_FOREACH,
    T_SWITCH,
    T_CASE,
    T_DEFAULT,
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
    T_AND, // &&
    T_OR,  // ||
    T_NOT, // !

    // assignment
    T_ASSIGN,         // =
    T_PLUS_ASSIGN,    // +=
    T_MINUS_ASSIGN,   // -=
    T_STAR_ASSIGN,    // *=
    T_SLASH_ASSIGN,   // /=
    T_PERCENT_ASSIGN, // %=

    // Other operators
    T_SPREAD, // ...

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

    // Error
    T_UNKNOWN, // Unknown token => Lexer error

    // TODO: Data types ?

};

inline std::string token_type_to_string(TokenType type)
{
    switch (type)
    {
    case T_VARIABLE:
        return "T_VARIABLE";
    case T_IDENTIFIER:
        return "T_IDENTIFIER";
    case T_IF:
        return "T_IF";
    case T_ELSE:
        return "T_ELSE";
    case T_ELSEIF:
        return "T_ELSEIF";
    case T_WHILE:
        return "T_WHILE";
    case T_FOR:
        return "T_FOR";
    case T_FOREACH:
        return "T_FOREACH";
    case T_SWITCH:
        return "T_SWITCH";
    case T_CASE:
        return "T_CASE";
    case T_DEFAULT:
        return "T_DEFAULT";
    case T_BREAK:
        return "T_BREAK";
    case T_CONTINUE:
        return "T_CONTINUE";
    case T_RETURN:
        return "T_RETURN";
    case T_FUNCTION:
        return "T_FUNCTION";
    case T_CLASS:
        return "T_CLASS";
    case T_EXTENDS:
        return "T_EXTENDS";
    case T_PUBLIC:
        return "T_PUBLIC";
    case T_PRIVATE:
        return "T_PRIVATE";
    case T_PROTECTED:
        return "T_PROTECTED";
    case T_TRY:
        return "T_TRY";
    case T_CATCH:
        return "T_CATCH";
    case T_FINALLY:
        return "T_FINALLY";
    case T_THROW:
        return "T_THROW";
    case T_NEW:
        return "T_NEW";
    case T_GLOBAL:
        return "T_GLOBAL";
    case T_STATIC:
        return "T_STATIC";
    case T_TRUE:
        return "T_TRUE";
    case T_FALSE:
        return "T_FALSE";
    case T_NULL:
        return "T_NULL";
    case T_INTEGER:
        return "T_INTEGER";
    case T_FLOAT:
        return "T_FLOAT";
    case T_STRING:
        return "T_STRING";
    case T_PLUS:
        return "T_PLUS";
    case T_MINUS:
        return "T_MINUS";
    case T_STAR:
        return "T_STAR";
    case T_SLASH:
        return "T_SLASH";
    case T_PERCENT:
        return "T_PERCENT";
    case T_INCREMENT:
        return "T_INCREMENT";
    case T_DECREMENT:
        return "T_DECREMENT";
    case T_COALESC:
        return "T_COALESC";
    case T_DOT:
        return "T_DOT";
    case T_ARROW:
        return "T_ARROW";
    case T_EQUAL:
        return "T_EQUAL";
    case T_NOT_EQUAL:
        return "T_NOT_EQUAL";
    case T_TRIPLE_EQUAL:
        return "T_TRIPLE_EQUAL";
    case T_NOT_TRIPLE_EQUAL:
        return "T_NOT_TRIPLE_EQUAL";
    case T_GREATER:
        return "T_GREATER";
    case T_LESS:
        return "T_LESS";
    case T_GREATER_EQUAL:
        return "T_GREATER_EQUAL";
    case T_LESS_EQUAL:
        return "T_LESS_EQUAL";
    case T_AND:
        return "T_AND";
    case T_OR:
        return "T_OR";
    case T_NOT:
        return "T_NOT";
    case T_ASSIGN:
        return "T_ASSIGN";
    case T_PLUS_ASSIGN:
        return "T_PLUS_ASSIGN";
    case T_MINUS_ASSIGN:
        return "T_MINUS_ASSIGN";
    case T_STAR_ASSIGN:
        return "T_STAR_ASSIGN";
    case T_SLASH_ASSIGN:
        return "T_SLASH_ASSIGN";
    case T_PERCENT_ASSIGN:
        return "T_PERCENT_ASSIGN";
    case T_SPREAD:
        return "T_SPREAD";
    case T_COMMENT:
        return "T_COMMENT";
    case T_MULTILINE_COMMENT:
        return "T_MULTILINE_COMMENT";
    case T_LPAREN:
        return "T_LPAREN";
    case T_LBRACKET:

        return "T_LBRACKET";
    case T_LBRACE:
        return "T_LBRACE";
    case T_RPAREN:
        return "T_RPAREN";
    case T_RBRACE:
        return "T_RBRACE";
    case T_RBRACKET:
        return "T_RBRACKET";
    case T_COMMA:
        return "T_COMMA";
    case T_EQ_ARROW:
        return "T_EQ_ARROW";
    case T_COLON:
        return "T_COLON";
    case T_SEMICOLON:
        return "T_SEMICOLON";
    case T_EOF:
        return "T_EOF";
    case T_EOL:
        return "T_EOL";
    case T_UNKNOWN:
        return "T_UNKNOWN";
    case T_AS:
        return "T_AS";
    default:
        return "Unknown token";
    }

    return "Unknown token";
}
