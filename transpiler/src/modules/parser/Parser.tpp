#pragma once

#include "parser/Parser.hpp"
#include <stack>
#include <algorithm>

template <typename TokenType>
Parser<TokenType>::Parser(Scanner<TokenType> &scanner, Grammar &grammar) : scanner(scanner), grammar(grammar)
{
    // this->S = &Parser::Program;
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
bool Parser<TokenType>::parse(const std::string &input)
{
    // Precedence analysis with stack and LL(1) parsing table
    this->scanner.set_content(input);
    const LL1_Table &table = this->grammar.get_LL1_table();
    // table.print();
    std::stack<std::string> stack;

    const std::string end_marker = "EOF";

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
        // this->next_token();
        // std::cout << "next token is " << this->current_token << std::endl;

        // std::cout << "stack is now:" << std::endl;
        // for (std::stack<std::string> dump = stack; !dump.empty(); dump.pop())
        // {
        //     std::cout << dump.top() << std::endl;
        // }
        // std::cout << "where top is " << top << std::endl;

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
