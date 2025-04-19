#pragma once

#include "parser/Parser.hpp"
#include "utils/StrUtils.hpp"
#include "utils/VectorUtils.hpp"
#include "preprocessor/Comment.hpp"
#include <stack>
#include <algorithm>

template <typename TokenType>
Parser<TokenType>::Parser(Scanner<TokenType> &scanner, SemanticAnalyzer &semantic_analyzer, ParsingStrategy *strat)
    : scanner(scanner), grammar(strat->get_parsing_grammar()), semantic_analyzer(semantic_analyzer), expression_call_counter(0), num_of_params(0), default_exp_end_marker(strat->get_expression_end_marker())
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
    case TokenType::T_EOL:
        return Grammar::EOL_TERMINAL;
    case TokenType::T_INDENT:
        return Grammar::INDENT_TERMINAL;
    case TokenType::T_DEDENT:
        return Grammar::DEDENT_TERMINAL;
    default:
        return token.get_value();
    }
}

template <typename TokenType>
void Parser<TokenType>::ensure_is_expression(const std::string &input, std::vector<Rule> *derivation_sequence, bool perform_semantic_own_rules)
{
    // std::string i = input;
    // every expression needs to end with a semicolon
    // if (!StrUtils::ends_with(i, end_marker))
    // {
    //     i += end_marker;
    // }
    // ScannerSavePoint save = this->scanner.save();
    Scanner<TokenType> save = this->scanner;
    Token<TokenType> token_save = this->current_token;
    // std::cout << "saved token is " << token_save << std::endl;
    // std::cout << "and peek token after saved is " << this->scanner.peek_token() << std::endl;
    // this->parse_expressions = false; // disable expression parsing to avoid infinite recursion
    static const Grammar used_grammar = Grammar(this->grammar, this->e_parser->start_nonterminal());
    // std::cout << "calling predictive analysis with current token being " << this->current_token << std::endl;
    this->predictive_analysis(input, this->e_parser->start_nonterminal(), used_grammar, derivation_sequence, perform_semantic_own_rules);
    // this->parse_expressions = true; // enable expression parsing
    this->scanner = save;
    this->current_token = token_save;
    // std::cout << "restored token is " << this->current_token << std::endl;
    // std::cout << "and peek is " << this->scanner.peek_token() << std::endl;

    // build tree
    // for (const Rule &r : derivation_sequence)
    // {
    //     std::cout << "rule applied: " << r.to_string() << std::endl;
    //     // if (r.get_lhs() == this->e_parser->start_nonterminal())
    //     // {
    //     //     return true;
    //     // }
    // }
    // bool derives_expression = VectorUtils::vector_any<Rule>(derivation_sequence, [this](const Rule &r)
    //                                                         { return r.get_lhs() == this->e_parser->start_nonterminal(); });

    // if (derives_expression)
    // {
    //     // build expression AST
    //     VectorUtils::reverse_in_place(derivation_sequence);
    //     std::vector<Rule> expression_derivation =
    //         VectorUtils::filter_until<Rule>(derivation_sequence, [this](const Rule &r)
    //                                         { return r.get_lhs() == this->e_parser->start_nonterminal() && r.get_lhs() != this->grammar.start_nonterminal(); }, true);

    //     for (const Rule &r : expression_derivation)
    //     {
    //         std::cout << "rule applied in expr derivation: " << r.to_string() << std::endl;
    //     }

    //     return true;
    // }

    // return true;
}

static inline void handle_block_end(bool &in_function, bool &in_class)
{
    if (in_function)
    {
        in_function = false;
    }
    else if (in_class)
    {
        in_class = false;
    }
}

// template <typename TokenType>
// void Parser<TokenType>::fill_symtables(const std::string &N, bool &in_function, bool &in_class)
// {
//     static bool first_id_classname = false;
//     static bool dont_fill = false;
//     if (N == "CLASSDEF")
//     {
//         first_id_classname = true;
//     }

//     if (N == "EXPRESSION")
//     {
//         // do not fill expressions because they require special handling
//         dont_fill = true;
//     }

//     if (N == "FUNCTIONBODY")
//     {
//         in_function = true;
//     }

//     if (N == "CLASSB")
//     {
//         std::cout << "in class" << std::endl;
//         in_class = true;
//     }

//     if (N == "IDENTIFIER" && !dont_fill)
//     {
//         // place into symbol table
//         std::cout << "placing symbol " << this->current_token.get_value() << " into symbol table, in_class?" << in_class << "in_function?" << in_function << "class name?" << first_id_classname << std::endl;
//         first_id_classname = false;
//         dont_fill = false;
//     }
// }

template <typename TokenType>
std::string Parser<TokenType>::translate_end_marker(const Symbol &marker) const
{
    if (marker == "EOL")
    {
        return "\n";
    }

    return marker;
}

template <typename TokenType>
size_t Parser<TokenType>::count_token_type_till(TokenType type, TokenType end_type)
{
    // ScannerSavePoint save = this->scanner.save();
    Scanner<TokenType> save = this->scanner;
    Token<TokenType> token_save = this->current_token;

    size_t bracket_counter = 0, paren_counter = 0, count = 0;

    while (this->current_token != end_type)
    {
        if (this->current_token == TokenType::T_COMMENT || this->current_token == TokenType::T_MULTILINE_COMMENT)
        {
            this->next_token();
            continue;
        }

        if (this->current_token == TokenType::T_LPAREN)
        {
            paren_counter++;
        }
        else if (this->current_token == TokenType::T_RPAREN)
        {
            paren_counter--;
        }
        else if (this->current_token == TokenType::T_LBRACKET)
        {
            bracket_counter++;
        }
        else if (this->current_token == TokenType::T_RBRACKET)
        {
            bracket_counter--;
        }

        if (paren_counter < 0 || bracket_counter < 0)
        {
            break;
        }

        if (this->current_token == type && paren_counter == 0 && bracket_counter == 0)
        {
            count++;
        }

        this->next_token();
    }

    this->scanner = save;
    this->current_token = token_save;

    return count;
}

template <typename TokenType>
std::string Parser<TokenType>::first_token_value_of(const std::set<Symbol> &symbols)
{
    // ScannerSavePoint save = this->scanner.save();
    Scanner<TokenType> save = this->scanner;
    Token<TokenType> token_save = this->current_token;

    std::string value;
    while (value != this->default_exp_end_marker)
    {
        if (symbols.find(this->current_token.get_value()) != symbols.end())
        {
            value = this->current_token.get_value();
            break;
        }

        this->next_token();
        value = this->current_token.get_value();
    }

    this->scanner = save;
    this->current_token = token_save;

    return value;
}

template <typename TokenType>
void Parser<TokenType>::predictive_analysis(const std::string &input, const std::string &start_nonterminal, const Grammar &g, std::vector<Rule> *derivation_sequence, bool parse_expressions)
{
    static bool in_function = false;
    static bool in_class = false;

    this->scanner.reset_content();
    // Precedence analysis with stack and LL(1) parsing table
    // std::cout << "input is " << input << std::endl;
    this->scanner.set_content(input);

    // std::cout << "current token is at start of predictive analysis " << this->current_token << std::endl;

    const LL1_Table &table = g.get_LL1_table();
    // table.print();
    std::stack<std::string> stack;

    const std::string end_marker = Grammar::END_MARKER;

    const Symbol &expression_start_nonterminal = this->e_parser->start_nonterminal();

    const std::map<Symbol, std::set<Symbol>> grammar_follow = g.Follow();

    const std::set<Symbol> expression_follow_set = grammar_follow.at(expression_start_nonterminal);

    std::string expression_end_marker(this->default_exp_end_marker);

    stack.push(end_marker);
    stack.push(start_nonterminal);

    bool build_tree = parse_expressions;

    unsigned rule_cnt = 0;

    size_t total_params_count = this->num_of_params;
    this->num_of_params = 0;
    size_t current_param = total_params_count;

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

    // std::cout << "current token is after init " << this->current_token << std::endl;

    bool calculated = false;
    while (true)
    {

        // std::cout << "current tokn is " << this->current_token << std::endl;
        if (this->current_token == TokenType::T_ECHO && !calculated)
        {
            // TODO: Prettier, more generic
            // Handle echo
            total_params_count = this->count_token_type_till(TokenType::T_COMMA, TokenType::T_SEMICOLON) + 1;
            current_param = total_params_count;
            this->end_marker_when_last_param = this->default_exp_end_marker;
            calculated = true;
        }
        else if (this->current_token != TokenType::T_ECHO)
        {

            calculated = false;
        }

        if (this->current_token == TokenType::T_COMMENT || this->current_token == TokenType::T_MULTILINE_COMMENT)
        {
            Comment c(this->current_token.get_value(), this->current_token == TokenType::T_MULTILINE_COMMENT);

            this->semantic_analyzer.handle_comment(c);
            this->next_token();
            continue;
        }

        std::string &top = stack.top();
        // std::cout << "stack top is " << top << std::endl;
        // std::cout << "next token is " << this->current_token << std::endl;

        if (g.is_non_terminal(top) && StrUtils::starts_with(top, expression_start_nonterminal))
        {
            const std::set<Symbol> top_follow = grammar_follow.at(top);

            // If it has only one follow symbol and it is in the expression follow set
            if (expression_follow_set.find(*top_follow.begin()) != expression_follow_set.end())
            {
                if (top_follow.size() == 1)
                {
                    // std::cout << "setting marker to " << *top_follow.begin() << std::endl;
                    expression_end_marker = *top_follow.begin();
                }
                else if (top == "EXPRESSIONLHS")
                {
                    std::string marker = this->first_token_value_of(top_follow);

                    std::cout << "found marker `" << marker << "`" << std::endl;
                    std::cout << "found marker empty? " << marker.empty() << std::endl;

                    // for (const Symbol &s : top_follow)
                    // {
                    //     std::cout << "follow of " << top << " is " << s << std::endl;
                    // }

                    if (!marker.empty())
                        expression_end_marker = marker;
                }
            }
        }

        if (top == expression_start_nonterminal && rule_cnt != 0)
        {
            // Handle expression parsing
            // std::cout << "call counter is " << this->expression_call_counter << std::endl;

            if (total_params_count != 0)
            {
                // std::cout << "total params count is " << total_params_count << std::endl;
                // there are some params
                if (current_param > 0)
                    current_param--;

                // std::cout << "current param is " << current_param << std::endl;
                expression_end_marker = current_param == 0 ? this->end_marker_when_last_param : ",";
                if (current_param == 0)
                {
                    // Reset
                    total_params_count = 0;
                    this->end_marker_when_last_param = "";
                    // this->end_marker_when_last_param = "";
                }

                std::cout << "set exp mrkr to " << expression_end_marker << std::endl;
            }
            else if (this->end_marker_when_last_param != "")
            {
                std::cout << "exp" << std::endl;
                expression_end_marker = this->end_marker_when_last_param;
            }

            std::vector<Rule> *existing_seq = this->expression_call_counter == 0 ? nullptr : derivation_sequence;

            // std::cout << "existing_seq nullptr? and has size " << ((existing_seq != nullptr) ? existing_seq->size() : 0) << std::endl;

            this->e_parser->parse_expression(this->translate_end_marker(expression_end_marker),
                                             this->expression_call_counter == 0, existing_seq);

            stack.pop();
            // std::cout << "Expression parsed" << std::endl;
            expression_end_marker = this->default_exp_end_marker;
            continue;
        }

        if (top == "}")
        {
            // Careful: This is only for PHP's grammar!
            handle_block_end(in_function, in_class);
        }

        // this->fill_symtables(top, in_function, in_class);

        if (top == end_marker)
        {
            // return this->current_token == TokenType::T_EOF;
            if (this->current_token != TokenType::T_EOF)
            {
                // Error
                // std::cerr << "Error: End marker mismatch: " << top << " and " << this->current_token << std::endl;
                throw SyntaxError("End marker mismatch: " + top + " and " + this->current_token.get_value());
            }
            else
            {
                // Success
                stack.pop();
                return;
            }
        }
        else if (g.is_terminal(top))
        {
            std::cout << "top (" << top << ") is terminal, equals current token? (" << this->current_token << ")" << std::endl;
            if (this->current_token.val_equals(top))
            {
#ifdef PARSER_DEBUG
                std::cout << "terminal match: " << top << " and " << this->current_token << std::endl;
#endif
                stack.pop();
                this->next_token();
                std::cout << "loaded next token " << this->current_token << std::endl;
            }
            else
            {
                // Error
                // std::cerr << "Error: Terminal mismatch: " << top << " and " << this->current_token << std::endl;
                throw SyntaxError("Terminal mismatch: " + top + " and " + this->current_token.get_value() + " near " + this->scanner.get_current_position());
            }
        }
        else if (g.is_non_terminal(top))
        {
            std::string N = top;
            try
            {
                const std::string &k = this->determine_LL1_key(this->current_token);
                Rule r_copy = table.get_rule(N, k);
                // Rule r_copy = r;
                r_copy.clear_terminal_substitutions();
                if (k != this->current_token.get_value() && k != Grammar::EOF_TERMINAL)
                    r_copy.add_terminal_substitution(k, this->current_token.get_value());

                // std::cout << "applied rule: " << r_copy.to_string() << std::endl;
                if (derivation_sequence != nullptr)
                {
                    // std::cout << "putting rule " << r_copy.to_string() << " into derivation sequence" << std::endl;
                    derivation_sequence->push_back(r_copy);
                }

                // std::cout << "parse expression is " << parse_expressions << std::endl;
                if (build_tree)
                {
                    this->semantic_analyzer.semantic_analysis(r_copy);
                    // std::cout << "expanded ast with rule " << r_copy.to_string() << std::endl;
                }

#ifdef PARSER_DEBUG
                std::cout << "Rule: " << r_copy.to_string() << std::endl;
#endif
                rule_cnt++;
                stack.pop();

                const std::vector<std::string> &right_side = r_copy.get_rhs();
                std::vector<std::string> right_side_reversed = VectorUtils::reverse_copy(right_side);
                for (const std::string &symbol : right_side_reversed)
                {
                    stack.push(symbol);
                }

                // std::cout << "stack top is " << stack.top() << std::endl;
            }
            catch (const std::out_of_range &e)
            {
                // Error
                // std::cerr << "Error: No rule found for " << N << " and " << this->current_token << std::endl;
                throw SyntaxError("No rule found for " + N + " and " + this->current_token.get_value());
            }
        }
        else
        {
            // Error
            // std::cerr << "Error: Invalid symbol on stack: " << top << std::endl;
            throw SyntaxError("Invalid symbol on stack: " + top);
        }
    }
}

template <typename TokenType>
void Parser<TokenType>::parse(const std::string &input, std::vector<Rule> *derivation_sequence)
{
    this->predictive_analysis(input, this->grammar.start_nonterminal(), this->grammar, derivation_sequence);
}

template <typename TokenType>
Parser<TokenType>::~Parser() noexcept
{
    delete this->e_parser;
}

template <typename TokenType>
const AST &Parser<TokenType>::get_ast() const
{
    return this->semantic_analyzer.get_ast();
}
