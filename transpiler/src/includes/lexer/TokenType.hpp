#pragma once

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
