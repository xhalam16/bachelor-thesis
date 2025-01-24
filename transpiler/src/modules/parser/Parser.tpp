#pragma once

#include "parser/Parser.hpp"

// Parser::Parser(const std::string &program, Scanner &scanner) : program(program), scanner(scanner)
// {
//     this->S = &Parser::Program;
// }

// void Parser::next_token()
// {
//     this->current_token = this->scanner.next_token();
// }

// bool Parser::parse()
// {
//     this->next_token();
//     // Program is the starting rule
//     return (this->*S)();
// }

// inline bool Parser::Program()
// {
//     bool result = false;
//     if (this->current_token.is_any(
//             T_IF, T_WHILE, T_FOR, T_FOREACH, T_SWITCH, T_TRY, T_THROW, T_CLASS, T_FUNCTION,
//             T_RETURN, T_DOLLAR))
//     {
//         // Application of the rule: PROGRAM ::= STATEMENT PROGRAM
//         result = this->Statement() && this->Program();
//     }
//     else if (this->current_token.is_any(T_EOF))
//     {
//         // Aplication of the rule: PROGRAM ::= EOF
//         result = true;
//     }

//     return result;
// }

// inline bool Parser::Statement()
// {
//     bool result = false;

//     if (this->current_token.is_any(T_IF, T_WHILE, T_FOR, T_FOREACH, T_SWITCH, T_TRY, T_THROW, T_RETURN, T_DOLLAR))
//     {
//         // Application of the rule: STATEMENT ::= COMMAND
//         result = this->Command();
//     }
//     else if (this->current_token.is_any(T_CLASS))
//     {
//         // Application of the rule: STATEMENT ::= CLASSDEF
//         result = this->ClassDef();
//     }
//     else if (this->current_token.is_any(T_FUNCTION))
//     {
//         // Application of the rule: STATEMENT ::= FUNCTIONDEF
//         result = this->FunctionDef();
//     }

//     return result;
// }

// inline bool Parser::WhileStatement()
// {
//     // Application of the rule: WHILESTATEMENT ::= while ( CONDITION ) BLOCK
//     if (!this->current_token.is_any(T_WHILE))
//         return false;

//     this->next_token();
//     if (!this->current_token.is_any(T_LPAREN))
//         return false;

//     this->next_token();

//     if (!this->Condition())
//         return false;

//     if (!this->current_token.is_any(T_RPAREN))
//         return false;

//     this->next_token();

//     return this->Block();
// }

// inline bool Parser::IfStatement()
// {
//     // Application of the rule: IFSTATEMENT ::= if ( CONDITION ) BLOCK ELSEIFSTATEMENT ELSESTATEMENT
//     if (!this->current_token.is_any(T_IF))
//         return false;

//     this->next_token();
//     if (!this->current_token.is_any(T_LPAREN))
//         return false;

//     this->next_token();

//     if (!this->Condition())
//         return false;

//     if (!this->current_token.is_any(T_RPAREN))
//         return false;

//     this->next_token();

//     return this->Block() && this->ElseIfStatement() && this->ElseStatement();
// }

// inline bool Parser::SwitchStatement()
// {
//     // Application of the rule: SWITCHSTATEMENT ::= switch ( EXPRESSION ) { SWITCHBODY }
//     if (!this->current_token.is_any(T_SWITCH))
//         return false;

//     this->next_token();

//     if (!this->current_token.is_any(T_LPAREN))
//         return false;

//     this->next_token();

//     if (!this->Expression())
//         return false;

//     if (!this->current_token.is_any(T_RPAREN))
//         return false;

//     this->next_token();

//     if (!this->current_token.is_any(T_LBRACE))
//         return false;

//     this->next_token();

//     if (!this->SwitchBody())
//         return false;

//     bool r = this->current_token.is_any(T_RBRACE);
//     this->next_token();

//     return r;
// }

// inline bool Parser::AssignStatement()
// {
//     // Application of the rule: ASSIGNSTATEMENT ::= LVALUE ASSIGN RVALUE
//     // Check for dollar, since its in the column of the LL-table that leads to this rule
//     if (!this->current_token.is_any(T_DOLLAR))
//         return false;

//     return this->LValue() && this->Assign() && this->RValue();
// }

// inline bool Parser::FunctionDef()
// {
//     // Application of the rule: FUNCTIONDEF ::= function IDENTIFIER ( PARAMETERS ) { BODY }

//     if (!this->current_token.is_any(T_FUNCTION))
//         return false;

//     this->next_token();

//     if (!this->Identifier())
//         return false;

//     if (!this->current_token.is_any(T_LPAREN))
//         return false;

//     this->next_token();

//     if (!this->Parameters())
//         return false;

//     if (!this->current_token.is_any(T_RPAREN))
//         return false;

//     this->next_token();

//     if (!this->current_token.is_any(T_LBRACE))
//         return false;

//     this->next_token();

//     if (!this->Body())
//         return false;

//     bool r = this->current_token.is_any(T_RBRACE);
//     this->next_token();

//     return r;
// }

// inline bool Parser::TryCatchStatement()
// {
//     // Application of the rule: TRYSTATEMENT ::= try BLOCK CATCHORFINALLYSTATEMENT
//     if (!this->current_token.is_any(T_TRY))
//         return false;

//     this->next_token();

//     return this->Block() && this->CatchOrFinallyStatement();
// }

// inline bool Parser::ThrowStatement()
// {
//     // Application of the rule: THROWSTATEMENT ::= throw EXPRESSION
//     if (!this->current_token.is_any(T_THROW))
//         return false;

//     this->next_token();

//     return this->Expression();
// }

// inline bool Parser::ClassDef()
// {
//     // Application of the rule: CLASSDEF ::= class CLASSNAME INHERITANCE { CLASSBODY }
//     if (!this->current_token.is_any(T_CLASS))
//         return false;

//     this->next_token();

//     if (!(this->ClassName() && this->Inheritance()))
//         return false;

//     if (!this->current_token.is_any(T_LBRACE))
//         return false;

//     this->next_token();

//     if (!this->ClassBody())
//         return false;

//     bool r = this->current_token.is_any(T_RBRACE);
//     this->next_token();

//     return r;
// }

// inline bool Parser::Condition()
// {
//     bool result = false;

//     if (this->current_token.is_any(T_NEW,
//                                    T_RPAREN,
//                                    T_RBRACKET,
//                                    T_NOT,
//                                    T_INCREMENT,
//                                    T_DECREMENT,
//                                    T_DOLLAR,
//                                    T_IDENTIFIER,
//                                    T_ARRAY_KW))
//     {
//         // Application of the rule: CONDITION ::= EXPRESSION
//         result = this->Expression();
//     }

//     return result;
// }

// inline bool Parser::Block()
// {
//     bool result = false;

//     if (this->current_token.is_any(T_IF, T_WHILE, T_FOR, T_SWITCH, T_TRY, T_THROW, T_FUNCTION, T_SEMICOLON, T_RETURN, T_DOLLAR))
//     {
//         // Application of the rule: BLOCK ::= SINGLELINESTATEMENT
//         result = this->SingleLineStatement();
//     }
//     else if (this->current_token.is_any(T_LBRACE))
//     {
//         // Application of the rule: BLOCK ::= { BODY }
//         this->next_token();

//         if (!this->Body())
//             return false;

//         result = this->current_token.is_any(T_RBRACE);
//         this->next_token();
//     }

//     return result;
// }

// inline bool Parser::AccessModifier()
// {
//     if (this->current_token.is_any(T_PUBLIC, T_PRIVATE, T_PROTECTED))
//     {
//         // Application of the rules: ACCESSMODIFIER ::= public | private | protected
//         this->next_token();
//         return true;
//     }

//     return false;
// }

// inline bool Parser::Arguments()
// {
//     bool result = false;
//     if (this->current_token.is_any(
//             T_NOT, T_DOLLAR, T_LPAREN, T_INCREMENT, T_DECREMENT, T_STRING,
//             T_FALSE, T_TRUE, T_IDENTIFIER, T_NEW, T_NULL, T_INTEGER, T_FLOAT))
//     {
//         // Application of the rule: ARGUMENTS ::= EXPRESSION, ARGUMENTS
//         if (!this->Expression())
//             return false;

//         if (!this->current_token.is_any(T_COMMA))
//             return false;

//         this->next_token();

//         result = this->Arguments();
//     }
//     else if (this->current_token.is_any(T_RPAREN))
//     {
//         // Application of the rule: ARGUMENTS ::= ε
//         result = true;
//     }

//     return result;
// }

// inline bool Parser::ArgumentsRest()
// {
//     bool result = false;
//     if (this->current_token.is_any(T_COMMA))
//     {
//         // Application of the rule: ARGUMENTSREST ::= , EXPRESSION ARGUMENTSREST
//         this->next_token();

//         result = this->Expression() && this->ArgumentsRest();
//     }
//     else if (this->current_token.is_any(T_RPAREN))
//     {
//         // Application of the rule: ARGUMENTSREST ::= ε
//         result = true;
//     }

//     return result;
// }

// inline bool Parser::Array()
// {
//     bool result = false;
//     if (this->current_token.is_any(T_LBRACKET))
//     {
//         // Application of the rule: ARRAY ::= INDEXEDARRAY
//         result = this->IndexedArray();
//     }
//     else if (this->current_token.is_any(T_ARRAY_KW))
//     {
//         // Application of the rule: ARRAY ::= ASSOCIATIVEARRAY
//         result = this->AssociativeArray();
//     }

//     return result;
// }

// inline bool Parser::ArrayElements()
// {

// }

template <typename TokenType>
Parser<TokenType>::Parser(Scanner<TokenType> &scanner) : scanner(scanner)
{
    // this->S = &Parser::Program;
}
