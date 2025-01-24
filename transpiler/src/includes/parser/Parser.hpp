#pragma once
#include "scanner/Scanner.hpp"

template <typename TokenType>
class Parser
{
    Scanner<TokenType> &scanner;

    Token<TokenType> current_token;

    bool (Parser::*S)();

    void next_token();

    // inline bool Program();

    // inline bool Statement();

    // inline bool WhileStatement();

    // inline bool IfStatement();

    // inline bool SwitchStatement();

    // inline bool AssignStatement();

    // inline bool FunctionDef();

    // inline bool TryCatchStatement();

    // inline bool ThrowStatement();

    // inline bool ClassDef();

    // inline bool Condition();

    // inline bool Block();

    // inline bool AccessModifier();

    // inline bool Arguments();

    // inline bool ArgumentsRest();

    // inline bool Array();

    // inline bool ArrayElements();

public:
    // TODO: Provide also LL(1) parsing table
    Parser(Scanner<TokenType> &scanner);

    bool parse(const std::string &input);

    ~Parser() noexcept = default;
};

#include "../modules/parser/Parser.tpp"
