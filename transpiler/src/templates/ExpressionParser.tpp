#pragma once

#include "parser/ExpressionParser.hpp"

#include <iostream>
#include <algorithm>

template <typename TokenType>
ExpressionParser<TokenType>::ExpressionParser(Parser<TokenType> &parent_parser, const Grammar expression_grammar,
                                              const PrecedenceTable &prec_table)
    : parent_parser(parent_parser), precedence_table(prec_table), expression_grammar(expression_grammar)
{
}

template <typename TokenType>
bool ExpressionParser<TokenType>::has_nonterminal(const std::string &symbol) const
{
    return this->expression_grammar.is_non_terminal(symbol);
}

template <typename TokenType>
bool ExpressionParser<TokenType>::has_terminal(const std::string &symbol) const
{
    return this->expression_grammar.is_terminal(symbol);
}

template <typename TokenType>
const std::string &ExpressionParser<TokenType>::start_nonterminal() const
{
    return this->expression_grammar.start_nonterminal();
}

template <typename TokenType>
Token<TokenType> ExpressionParser<TokenType>::get_terminal_nearest_top(const DirectAccessStack<ExpressionParserStackElement> &stack) const
{
    for (auto it = stack.begin(); it != stack.end(); ++it)
    {
        if (it->is_terminal())
        {
            return *static_cast<const Token<TokenType> *>(it->data);
        }
    }

    throw std::runtime_error("No terminal found on the stack");
}

template <typename TokenType>
const Rule &ExpressionParser<TokenType>::find_rule_with_rhs(const std::vector<std::string> &rhs, const std::vector<Rule> &rules) const
{
    for (const Rule &rule : rules)
    {
        if (rule.get_rhs() == rhs)
        {
            return rule;
        }
    }

    throw std::runtime_error("No rule found with rhs");
}

template <typename TokenType>
bool ExpressionParser<TokenType>::is_potential_rule(const Rule &r, const std::vector<std::string> &rhs) const
{
    // if the rule r has a terminal that is not in rhs, then it is not a potential rule
    for (const std::string &symbol : r.get_rhs())
    {
        if (this->has_terminal(symbol) && std::find(rhs.begin(), rhs.end(), symbol) == rhs.end())
        {
            return false;
        }
    }

    return true;
}

template <typename TokenType>
std::vector<Rule> ExpressionParser<TokenType>::expand_recursive_rules(const GrammarString &rhs) const
{
    // This function returns all rules in grammar
    // If they are recursive, then they are expanded to maximum size of rhs_max_length
    std::vector<Rule> result;
    size_t rhs_max_length = rhs.size();
    // std::cout << "max length is " << rhs_max_length << std::endl;
    unsigned skipped = 0;

    for (const Rule &rule : this->expression_grammar.rules())
    {
        // std::cout << "handling rule " << rule.to_string() << std::endl;
        std::string recursive_nonterminal;
        // The starting non-terminal is expected to be recursive, so we can safely skip it
        if (!rule.is_recursive(recursive_nonterminal) || !this->is_potential_rule(rule, rhs))
        {
            skipped++;
            result.push_back(rule);
            continue;
        }

        // Rule is recursive
        // Get all rules of that recursive nonterminal
        // std::cout << "recursive nonterminal is " << recursive_nonterminal << std::endl;

        std::vector<const Rule> nonterminal_rules = this->expression_grammar.lhs_rules(recursive_nonterminal);
        std::vector<const Rule> recursive_rules, nonrecursive_rules;

        // Separate recursive and non-recursive rules
        std::copy_if(nonterminal_rules.begin(), nonterminal_rules.end(), std::back_inserter(recursive_rules), [](const Rule &r)
                     { return r.is_recursive(); });

        std::copy_if(nonterminal_rules.begin(), nonterminal_rules.end(), std::back_inserter(nonrecursive_rules), [](const Rule &r)
                     { return !r.is_recursive(); });

        std::vector<Rule> potencial_rules;
        // recursive rules are expanded to each other, but only if the length of rhs is <= rhs_max_length
        for (int i = 0; i < recursive_rules.size(); i++)
        {
            potencial_rules.push_back(recursive_rules[i]);
            for (int j = 0; j < recursive_rules.size(); j++)
            {
                Rule r1 = recursive_rules[i];
                Rule r2 = recursive_rules[j];
                // std::cout << "r1 is " << r1.to_string() << std::endl;
                // std::cout << "r2 is " << r2.to_string() << std::endl;
                size_t rec_nonterminal_count_in_r2 = r2.nonterminal_position(recursive_nonterminal).size();

                // so the new size of r2 will be equal to:
                // r2.size() - rec_nonterminal_count_in_r2 + rec_nonterminal_count_in_r2 * r1.size()
                // = r2.size() + rec_nonterminal_count_in_r2 * (r1.size() - 1)

                size_t new_size = r2.get_rhs().size() + rec_nonterminal_count_in_r2 * (r1.get_rhs().size() - 1);
                std::vector<std::string> new_rhs = r2.get_rhs();
                while (new_rhs.size() + r1.get_rhs().size() - 1 <= rhs_max_length)
                {
                    // Aply r1 on new_rhs, but expand maximum of 1 nonterminal
                    r1.apply_on(new_rhs, 1);
                }
                // std::cout << "new rhs size is2 " << new_rhs.size() << std::endl;
                // if (new_rhs.size() <= rhs_max_length)
                // {
                potencial_rules.push_back(Rule(r2.get_lhs(), new_rhs));
                // }
                // std::cout << "loop end" << std::endl;
            }
        }

        // expanded rules into rules
        for (const Rule &r : potencial_rules)
        {
            result.push_back(r);

            // now apply every nonrecursive rule to the expanded rule and store it if it is <= rhs_max_length
            for (const Rule &nonrecursive_rule : nonrecursive_rules)
            {
                std::vector<std::string> new_rhs = r.get_rhs();
                nonrecursive_rule.apply_on(new_rhs);
                if (new_rhs.size() <= rhs_max_length)
                {
                    result.push_back(Rule(r.get_lhs(), new_rhs));
                }
            }
        }
    }
    return result;
}

template <typename TokenType>
const Rule ExpressionParser<TokenType>::topmost_rule(const std::vector<std::string> &rhs) const
{

    // Firstly, we need to expand all recursive rules in the grammar
    // So their right side with len(rhs) nonterminals
    // Example:
    // r1: <A> = <E> , <A>
    // r2: <A> = <E>
    // Length of rhs = 3
    // then we shall transform r1 to <A> = <E> , <E> , <E>

    Rule r;
    try
    {
        r = this->find_rule_with_rhs(rhs, this->expression_grammar.rules());
    }
    catch (const std::runtime_error &e)
    {

        // Rule not found initially, so we need to expand the recursive rules
        std::vector<Rule> expanded_rules = this->expand_recursive_rules(rhs);

        // for (const Rule &rule : expanded_rules)
        // {
        //     std::cout << "expanded rule is " << rule.to_string() << std::endl;
        // }

        // std::cout << std::endl;

        try
        {
            r = this->find_rule_with_rhs(rhs, expanded_rules);
        }
        catch (const std::runtime_error &e)
        {
            throw std::runtime_error("No rule found with rhs");
        }
    }

    // First, find a rule that derives rhs
    // Rule rule = this->find_rule_with_rhs(rhs);

    // // Then, check if there exists a rule r: A -> B, where B = lhs of rule
    // // If there is, then repeat the process with B
    // // If there is not, then return rule

    if (r.get_lhs() == this->expression_grammar.start_nonterminal())
    {
        return r;
    }

    Rule initial_rule(r);

    while (true)
    {
        try
        {
            const Rule topmost = this->find_rule_with_rhs({r.get_lhs()}, this->expression_grammar.rules());

            if (topmost.get_lhs() == this->expression_grammar.start_nonterminal())
            {
                return topmost;
            }

            r = topmost;
        }
        catch (const std::runtime_error &e)
        {
            // NO rule found with lhs = rule.get_lhs()
            return initial_rule;
        }
    }
}

template <typename TokenType>
const Symbol &ExpressionParser<TokenType>::token_to_precedence_key(const Token<TokenType> &token) const
{

    // Literals, identifiers, etc. are all classified as identifiers from the perspective of the parser
    if (token.is_any(TokenType::T_IDENTIFIER, TokenType::T_TRUE,
                     TokenType::T_FALSE, TokenType::T_NULL, TokenType::T_INTEGER, TokenType::T_FLOAT,
                     TokenType::T_STRING))
    {
        return Grammar::IDENTIFIER_PLACEHOLDER_TERMINAL;
    }

    return token.get_value();
}

// Stack top is on the right
static inline void print_stack(const DirectAccessStack<ExpressionParserStackElement> &stack)
{
    // PRINT IN REVERSE ORDER
    std::cout << "Stack: ";
    DirectAccessStack<ExpressionParserStackElement> copy = stack;
    copy.reverse();
    for (const ExpressionParserStackElement &e : copy)
    {
        std::cout << e.to_string() << " ";
    }

    std::cout << std::endl;
}

template <typename T>
static void cleanup(ExpressionParserStackElement &e)
{
    if (e.is_terminal())
        delete static_cast<const Token<T> *>(e.data);
    else if (e.is_nonterminal())
        delete static_cast<const Symbol *>(e.data);
}

static inline void transform_b(Symbol &b, const Symbol &end_marker, unsigned &opening_paren_cnt)
{
    if (b == "(")
        opening_paren_cnt++;
    else if (b == ")")
    {
        if (opening_paren_cnt == 0)
        {
            b = Grammar::EXP_END_MARKER_PLACEHOLDER;
        }
    }
    else if (b == end_marker)
    {
        b = Grammar::EXP_END_MARKER_PLACEHOLDER;
    }
}

template <typename TokenType>
bool ExpressionParser<TokenType>::has_only_end(const DirectAccessStack<ExpressionParserStackElement> &stack) const
{
    // if it only has $S , where S is the start nonterminal, and $ is end_marker then return true
    if (stack.size() != 2)
    {
        return false;
    }

    const ExpressionParserStackElement &top = stack.top();
    const ExpressionParserStackElement &second = stack.at(1);

    return top.to_string() == this->expression_grammar.start_nonterminal() && second.is_end_marker();
}

template <typename TokenType>
bool ExpressionParser<TokenType>::knows_token(const Token<TokenType> &token) const
{
    return this->precedence_table.has_row(this->token_to_precedence_key(token));
}

template <typename TokenType>
bool ExpressionParser<TokenType>::is_end(const Token<TokenType> &token, const Symbol &end_marker) const
{
    return token == TokenType::T_EOF || token.get_value() == end_marker;
}

template <typename TokenType>
bool ExpressionParser<TokenType>::parse_expression(const Symbol &end_marker)
{
    using Element = ExpressionParserStackElement;
    std::cout << "Parsing expression" << std::endl;
    std::cout << "current token is " << this->parent_parser.current_token << std::endl;
    const Token<TokenType> &curr_token = this->parent_parser.current_token;
    // this->parent_parser.next_token(); // Simulate reading the next token

    const PrecedenceTable &prec_table = this->precedence_table;
    const Symbol shifter = "<";
    // prec_table.print();
    DirectAccessStack<Element> stack;
    const Symbol &start_symbol = this->expression_grammar.start_nonterminal();
    stack.push(Element(&end_marker, Element::SymbolType::END_MARKER));
    Symbol b;

    unsigned opening_parenthesis_cnt = 0;

    do
    {
        if (!this->knows_token(curr_token) && !is_end(curr_token, end_marker))
        {
            // TODO: refactor this, probably move to parent parser
            std::cout << "idk token " << curr_token << std::endl;

            GrammarString unknown_rhs;
            const Token<TokenType> &unknown_token = curr_token;
            std::string unknown_input;
            while (!this->is_end(unknown_token, end_marker) && (!this->knows_token(unknown_token) || unknown_token == TokenType::T_IDENTIFIER))
            {
                // try
                // {
                //     const Rule topmost = this->find_rule_with_rhs({this->token_to_precedence_key(unknown_token)}, this->parent_parser.grammar.rules());
                //     GrammarString unknown_rhs_copy = unknown_rhs;
                //     unknown_rhs.push_back(topmost.get_lhs());

                //     // todo: reduce by parts
                // }
                // catch (const std::runtime_error &e)
                // {
                //     unknown_rhs.push_back(this->token_to_precedence_key(unknown_token));
                // }
                unknown_input += unknown_token.get_value();

                Token<TokenType> peek = this->parent_parser.scanner.peek_token();
                if (!this->is_end(peek, end_marker))
                {
                    this->parent_parser.next_token();
                }
                else
                {
                    break;
                }
            }

            // print unknown rhs
            // Rule r, topmost;
            // try
            // {
            //     r = this->find_rule_with_rhs(unknown_rhs, this->parent_parser.grammar.rules());
            //     topmost = this->topmost_rule({r.get_lhs()});
            // }
            // catch (const std::runtime_error &e)
            // {
            //     std::cerr << "Expression parser: Unknown rhs ";
            //     for (const std::string &s : unknown_rhs)
            //     {
            //         std::cerr << s << " ";
            //     }
            //     std::cerr << std::endl;
            //     return false;
            // }
            // if (!this->parent_parser->is_expression(unknown_input)){

            // }
            bool is_expression = this->parent_parser.is_expression(unknown_input);
            // this->parent_parser.next_token();

            std::cout << "next after is_expression is " << this->parent_parser.current_token << std::endl;

            if (!is_expression)
            {
                std::cerr << "Expression parser: Unknown input " << unknown_input << std::endl;
                return false;
            }

            stack.push(Element(new Symbol(this->expression_grammar.start_nonterminal()), Element::SymbolType::NONTERMINAL));
            print_stack(stack);
            std::cout << curr_token << std::endl;
            if (this->is_end(this->parent_parser.scanner.peek_token(), end_marker))
            {
                std::cout << "next token is end" << std::endl;
                this->parent_parser.next_token();
                return this->has_only_end(stack) && stack.clear(cleanup<TokenType>);
            }
            continue;
        }

        Symbol a; // row
        Token<TokenType> nearest_top;
        bool is_end_marker = false;
        try
        {
            nearest_top = this->get_terminal_nearest_top(stack);
            a = this->token_to_precedence_key(nearest_top); // row
        }
        catch (const std::runtime_error &e)
        {
            is_end_marker = true;
            a = Grammar::EXP_END_MARKER_PLACEHOLDER;
        }

        // const Token<TokenType> current_token = this->parent_parser.current_token;
        const Token<TokenType> *current_token = new Token<TokenType>(curr_token);
        std::cout << "current token is " << *current_token << std::endl;
        b = this->token_to_precedence_key(*current_token); // column
        transform_b(b, end_marker, opening_parenthesis_cnt);

        std::cout << "a: " << a << " b: " << b << std::endl;
        if (!prec_table.has_row(a) || !prec_table.has_col(b))
        {
            std::cerr << "Expression parser: No operation defined for " << a << " and " << b << std::endl;
            return false;
        }
        PrecedenceTableOperation op = prec_table.get_operation(a, b);
        std::cout << "operation is " << static_cast<int>(op) << std::endl;

        switch (op)
        {
        case PrecedenceTableOperation::EQUAL:
        {
            // push(b) && read next token
            if (b == ")")
                opening_parenthesis_cnt--;

            stack.push(Element(current_token, Element::SymbolType::TERMINAL));
            print_stack(stack);
            this->parent_parser.next_token();
            break;
        }
        case PrecedenceTableOperation::SHIFT:
        {
            // replace a for a< && push(b) && read next token
            Element before = is_end_marker ? Element(&end_marker, Element::SymbolType::END_MARKER) : Element(&nearest_top, Element::SymbolType::TERMINAL);
            bool b = stack.insert_before(Element(&shifter, Element::SymbolType::SHIFTER), before);
            stack.push(Element(current_token, Element::SymbolType::TERMINAL));
            print_stack(stack);
            this->parent_parser.next_token();
            break;
        }

        case PrecedenceTableOperation::REDUCE:
            try
            {
                // if <y on top of stack, then find rule r: X -> Y, where X is the _highest_ nonterminal AND Y derives y
                print_stack(stack);
                std::vector<Element> str_on_stack = stack.elements_before_first(Element(&shifter, Element::SymbolType::SHIFTER), false);
                // either there is no string y or there is no < on the stack
                if (str_on_stack.size() == 0)
                {
                    std::cerr << "Expression parser: No string y or no < on the stack" << std::endl;
                    return false;
                }

                // find the topmost rule that derives y
                std::reverse(str_on_stack.begin(), str_on_stack.end());
                GrammarString str;
                for (const Element &e : str_on_stack)
                {
                    std::string p = e.to_string();
                    if (e.is_terminal())
                    {
                        const Token<TokenType> *t = static_cast<const Token<TokenType> *>(e.data);
                        p = this->parent_parser.determine_LL1_key(*t);
                    }

                    str.push_back(p);
                }

                // print GrammarString
                std::cout << "GrammarString is ";
                for (const std::string &s : str)
                {
                    std::cout << s << " ";
                }

                Rule topmost = this->topmost_rule(str);
                std::cout << "Topmost rule is " << topmost.to_string() << std::endl;
                // replace y with X
                // +1 because we want to remove the shifter as well
                stack.pop(str_on_stack.size() + 1, cleanup<TokenType>);
                // stack.push(topmost.get_lhs());
                Symbol *lhs = new Symbol(topmost.get_lhs());
                stack.push(Element(lhs, Element::SymbolType::NONTERMINAL));
                print_stack(stack);
                break;
            }
            catch (const std::runtime_error &e)
            {
                std::cerr << "Expression parser: " << e.what() << std::endl;
                return false;
            }

        case PrecedenceTableOperation::NONE:
        {
            // error
            std::cerr << "Expression parser: No operation defined for " << a << " and " << b << std::endl;
            return false;
            break;
        }

        default:
            // should not happen
            std::cerr << "Expression parser: Unexpected error" << std::endl;
            return false;
            break;
        }

    } while (!(b == Grammar::EXP_END_MARKER_PLACEHOLDER && this->has_only_end(stack)));

    // cleanup
    stack.clear(cleanup<TokenType>);

    return true;
}
