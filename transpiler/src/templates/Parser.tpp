#pragma once

#include "parser/Parser.hpp"
#include "utils/StrUtils.hpp"
#include <stack>
#include <algorithm>

template <typename TokenType>
Parser<TokenType>::Parser(Scanner<TokenType> &scanner, ParsingStrategy *strat)
    : scanner(scanner), grammar(strat->get_parsing_grammar()), parse_expressions(true)
{
    // this->S = &Parser::Program;
    this->e_parser = new ExpressionParser<TokenType>(*this, strat->get_expression_grammar(), strat->get_precedence_table());
}

template <typename TokenType>
void Parser<TokenType>::next_token()
{
    this->current_token = this->scanner.next_token();
}

template <typename TokenType>
const std::string &Parser<TokenType>::determine_LL1_key(const Token<TokenType> &token) const
{
    switch (token.get_type())
    {
    case TokenType::T_IDENTIFIER:
        return Grammar::IDENTIFIER_PLACEHOLDER_TERMINAL;
    case TokenType::T_INTEGER:
    case TokenType::T_FLOAT:
        return Grammar::NUMBER_PLACEHOLDER_TERMINAL;
    case TokenType::T_STRING:
        return Grammar::STRING_PLACEHOLDER_TERMINAL;
    case TokenType::T_EOF:
        return Grammar::EOF_TERMINAL;
    default:
        return token.get_value();
    }
}

template <typename TokenType>
bool Parser<TokenType>::is_expression(const std::string &input, const std::string &end_marker)
{
    std::string i = input;
    // every expression needs to end with a semicolon
    if (!StrUtils::ends_with(i, end_marker))
    {
        i += end_marker;
    }
    std::vector<const Rule> derivation_sequence;
    ScannerSavePoint save = this->scanner.save();
    Token<TokenType> token_save = this->current_token;
    this->parse_expressions = false; // disable expression parsing to avoid infinite recursion
    bool result = this->parse(i, &derivation_sequence);
    this->parse_expressions = true; // enable expression parsing
    this->scanner.restore(save);
    this->current_token = token_save;

    if (!result)
        return false;

    for (const Rule &r : derivation_sequence)
    {
        if (r.get_lhs() == this->e_parser->start_nonterminal())
        {
            return true;
        }
    }

    return false;
}

template <typename TokenType>
bool Parser<TokenType>::parse(const std::string &input, std::vector<const Rule> *derivation_sequence)
{
    this->scanner.reset_content();
    // Precedence analysis with stack and LL(1) parsing table
    this->scanner.set_content(input);
    const LL1_Table &table = this->grammar.get_LL1_table();
    // table.print();
    std::stack<std::string> stack;

    const std::string end_marker = Grammar::END_MARKER;

    const Symbol &expression_start_nonterminal = this->e_parser->start_nonterminal();

    const std::map<Symbol, std::set<Symbol>> grammar_follow = this->grammar.Follow();

    const std::set<Symbol> expression_follow_set = grammar_follow.at(expression_start_nonterminal);

    std::string expression_end_marker(";");

    stack.push(end_marker);
    stack.push(this->grammar.start_nonterminal());

#ifdef TOKENS_DEBUG
    Token<TokenType> t;

    do
    {
        t = this->scanner.next_token();
        std::cout << t << std::endl;
    } while (t != TokenType::T_EOF);

    exit(0);
#endif

    this->next_token(); // Initialize current_token
    while (true)
    {

        std::string &top = stack.top();
        std::cout << "stack top is " << top << std::endl;
        // std::cout << "next token is " << this->current_token << std::endl;

        // std::cout << "stack is now:" << std::endl;
        // for (std::stack<std::string> dump = stack; !dump.empty(); dump.pop())
        // {
        //     std::cout << dump.top() << std::endl;
        // }
        // std::cout << "where top is " << top << std::endl;
        if (this->grammar.is_non_terminal(top) && StrUtils::starts_with(top, expression_start_nonterminal))
        {
            const std::set<Symbol> top_follow = grammar_follow.at(top);

            // If it has only one follow symbol and it is in the expression follow set
            if (top_follow.size() == 1 && expression_follow_set.find(*top_follow.begin()) != expression_follow_set.end())
            {
                expression_end_marker = *top_follow.begin();
            }
        }

        if (top == expression_start_nonterminal && this->parse_expressions)
        {
            // Handle expression parsing
            std::cout << "end marker is " << expression_end_marker << std::endl;
            if (!this->e_parser->parse_expression(expression_end_marker))
            {
                return false;
            }

            stack.pop();
            std::cout << "Expression parsed" << std::endl;
            continue;
        }

        if (top == end_marker)
        {
            return this->current_token == TokenType::T_EOF;
        }
        else if (this->grammar.is_terminal(top))
        {
            if (this->current_token.val_equals(top))
            {
#ifdef PARSER_DEBUG
                std::cout << "terminal match: " << top << " and " << this->current_token << std::endl;
#endif
                stack.pop();
                this->next_token();
            }
            else
            {
                // Error
                std::cerr << "Error: Terminal mismatch" << std::endl;
                return false;
            }
        }
        else if (this->grammar.is_non_terminal(top))
        {
            std::string N = top;
            try
            {
                const Rule &r = table.get_rule(N, this->determine_LL1_key(this->current_token));
                std::cout << "applied rule: " << r.to_string() << std::endl;
                if (derivation_sequence != nullptr)
                {
                    derivation_sequence->push_back(r);
                }

#ifdef PARSER_DEBUG
                std::cout << "Rule: " << r.to_string() << std::endl;
#endif
                stack.pop();

                const std::vector<std::string> &right_side = r.get_rhs();
                std::vector<std::string> right_side_reversed = right_side;
                std::reverse(right_side_reversed.begin(), right_side_reversed.end());
                for (const std::string &symbol : right_side_reversed)
                {
                    stack.push(symbol);
                }

                // std::cout << "stack top is " << stack.top() << std::endl;
            }
            catch (const std::out_of_range &e)
            {
                // Error
                std::cerr << "Error: No rule found for " << N << " and " << this->current_token << std::endl;
                return false;
            }
        }
        else
        {
            // Error
            std::cerr << "Error: Invalid symbol on stack: " << top << std::endl;
            return false;
        }
    }
}

template <typename TokenType>
Parser<TokenType>::~Parser() noexcept
{
    delete this->e_parser;
}
