#pragma once
#include "grammar/PrecedenceTable.hpp"
#include "grammar/Grammar.hpp"
#include "scanner/token/Token.hpp"
#include "utils/DirectAccessStack.hpp"
#include "core/ExpressionParserStackElement.hpp"
#include <stack>

template <typename TokenType>
class Parser;

template <typename TokenType>
class ExpressionParser
{
    // Has read-only access to current_token
    Parser<TokenType> &parent_parser;

    PrecedenceTable precedence_table;

    const Grammar expression_grammar;

    Token<TokenType> get_terminal_nearest_top(const DirectAccessStack<ExpressionParserStackElement> &stack) const;

    const Rule &find_rule_with_rhs(const std::vector<std::string> &rhs, const std::vector<Rule> &rules) const;

    const Rule topmost_rule(const std::vector<std::string> &rhs) const;

    std::vector<Rule> expand_recursive_rules(const GrammarString &rhs) const;

    const Symbol &token_to_precedence_key(const Token<TokenType> &token) const;

    bool has_only_end(const DirectAccessStack<ExpressionParserStackElement> &stack) const;

    bool is_potential_rule(const Rule &r, const std::vector<std::string> &rhs) const;

    bool knows_token(const Token<TokenType> &token) const;

    bool is_end(const Token<TokenType> &token, const Symbol &end_marker) const;

public:
    ExpressionParser(Parser<TokenType> &parent_parser, const Grammar expression_grammar,
                     const PrecedenceTable &prec_table);

    bool has_nonterminal(const std::string &symbol) const;

    bool has_terminal(const std::string &symbol) const;

    const std::string &start_nonterminal() const;

    bool parse_expression(const Symbol &end_marker);
};

#include "../templates/ExpressionParser.tpp"
