#pragma once
#include "scanner/Scanner.hpp"
#include "grammar/LL1_Table.hpp"
#include "grammar/Grammar.hpp"

template <typename TokenType>
class Parser
{
    Scanner<TokenType> &scanner;

    Token<TokenType> current_token;

    Grammar &grammar;

    bool (Parser::*S)();

    void next_token();

public:
    // TODO: Provide also LL(1) parsing table
    Parser(Scanner<TokenType> &scanner, Grammar &grammar);

    bool parse(const std::string &input);

    ~Parser() noexcept = default;

    const std::string &determine_LL1_key(const Token<TokenType> &token) const;
};

#include "../modules/parser/Parser.tpp"
