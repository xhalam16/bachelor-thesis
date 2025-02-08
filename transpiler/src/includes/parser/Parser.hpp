#pragma once
#include "scanner/Scanner.hpp"
#include "grammar/LL1_Table.hpp"
#include "grammar/Grammar.hpp"
#include "ExpressionParser.hpp"
#include "ParsingStrategy.hpp"

template <typename TokenType>
class Parser
{
    Scanner<TokenType> &scanner;

    Token<TokenType> current_token;

    const Grammar grammar; // This grammar must be LL(1)

    ExpressionParser<TokenType> *e_parser;

    // Expression Parser should be able to access scanner, grammars and current_token
    friend class ExpressionParser<TokenType>;

    void next_token();

public:
    Parser(Scanner<TokenType> &scanner, ParsingStrategy *strat);

    bool parse(const std::string &input);

    ~Parser() noexcept;

    const std::string &determine_LL1_key(const Token<TokenType> &token) const;
};

#include "../templates/Parser.tpp"
