#pragma once

#include "parser/ExpressionParser.hpp"
#include "utils/VectorUtils.hpp"
#include "utils/StrUtils.hpp"

#include <iostream>
#include <algorithm>

static inline void print_stack(const DirectAccessStack<ExpressionParserStackElement> &stack);

template <typename TokenType>
ExpressionParser<TokenType>::ExpressionParser(Parser<TokenType> &parent_parser, const Grammar expression_grammar,
                                              const PrecedenceTable &prec_table)
    : parent_parser(parent_parser), precedence_table(prec_table), expression_grammar(expression_grammar), leftmost_derivation_sequence()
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
Token<TokenType> ExpressionParser<TokenType>::get_terminal_nearest_top(const DirectAccessStack<StackElement> &stack) const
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
Token<TokenType> ExpressionParser<TokenType>::get_terminal_furthest_top(const DirectAccessStack<StackElement> &stack) const
{
    for (int i = stack.size() - 1; i >= 0; i--)
    {
        if (stack.at(i).is_terminal())
        {
            return *static_cast<const Token<TokenType> *>(stack.at(i).data);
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

    throw SyntaxError("No rule found with rhs");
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
    // unsigned skipped = 0;

    for (const Rule &rule : this->expression_grammar.rules())
    {
        // std::cout << "handling rule " << rule.to_string() << std::endl;
        std::string recursive_nonterminal;
        // The starting non-terminal is expected to be recursive, so we can safely skip it
        if (!rule.is_recursive(recursive_nonterminal) || !this->is_potential_rule(rule, rhs))
        {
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
        for (size_t i = 0; i < recursive_rules.size(); i++)
        {
            potencial_rules.push_back(recursive_rules[i]);
            for (size_t j = 0; j < recursive_rules.size(); j++)
            {
                Rule r1 = recursive_rules[i];
                Rule r2 = recursive_rules[j];
                // std::cout << "r1 is " << r1.to_string() << std::endl;
                // std::cout << "r2 is " << r2.to_string() << std::endl;
                // size_t rec_nonterminal_count_in_r2 = r2.nonterminal_position(recursive_nonterminal).size();

                // so the new size of r2 will be equal to:
                // r2.size() - rec_nonterminal_count_in_r2 + rec_nonterminal_count_in_r2 * r1.size()
                // = r2.size() + rec_nonterminal_count_in_r2 * (r1.size() - 1)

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
const Rule ExpressionParser<TokenType>::topmost_rule(const GrammarString &rhs, std::vector<Rule> *right_derivation_sequence)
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
        throw SyntaxError("No rule found with rhs " + StrUtils::join(rhs, ","));
        // Rule not found initially, so we need to expand the recursive rules
        // std::vector<Rule> expanded_rules = this->expand_recursive_rules(rhs);

        // try
        // {
        //     r = this->find_rule_with_rhs(rhs, expanded_rules);
        // }
        // catch (const std::runtime_error &e)
        // {
        //     throw std::runtime_error("No rule found with rhs");
        // }
    }
    // First, find a rule that derives rhs
    // Rule rule = this->find_rule_with_rhs(rhs);

    // // Then, check if there exists a rule r: A -> B, where B = lhs of rule
    // // If there is, then repeat the process with B
    // // If there is not, then return rule

    if (right_derivation_sequence != nullptr)
    {
        right_derivation_sequence->push_back(r);
    }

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

            if (right_derivation_sequence != nullptr)
            {
                right_derivation_sequence->push_back(topmost);
            }

            if (topmost.get_lhs() == this->expression_grammar.start_nonterminal())
            {
                return topmost;
            }

            r = topmost;
        }
        catch (const std::runtime_error &e)
        {
            // NO rule found with lhs = rule.get_lhs()
            if (right_derivation_sequence != nullptr)
            {
                right_derivation_sequence->push_back(initial_rule);
            }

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
        if (opening_paren_cnt == 0 && b == end_marker)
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
bool ExpressionParser<TokenType>::has_only_end(const DirectAccessStack<StackElement> &stack) const
{
    // if it only has $S , where S is the start nonterminal, and $ is end_marker then return true
    if (stack.size() != 2)
    {
        return false;
    }

    const StackElement &top = stack.top();
    const StackElement &second = stack.at(1);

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
const GrammarString ExpressionParser<TokenType>::stack_str_to_rhs(std::vector<StackElement> &stack_str) const
{
    GrammarString str;
    for (const StackElement &e : stack_str)
    {
        std::string p = e.to_string();
        if (e.is_terminal())
        {
            const Token<TokenType> *t = static_cast<const Token<TokenType> *>(e.data);
            p = this->parent_parser.determine_LL1_key(*t);
        }

        str.push_back(p);
    }

    return str;
}

template <typename TokenType>
void ExpressionParser<TokenType>::apply_terminal_substitutions(std::vector<Rule> *derivation_sequence, const Token<TokenType> &curr_token)
{
    if (derivation_sequence == nullptr)
    {
        return;
    }

    const std::string &k = this->parent_parser.determine_LL1_key(curr_token);

    for (Rule &r : *derivation_sequence)
    {
        if (k != curr_token.get_value() && k != Grammar::EOF_TERMINAL)
        {
            r.add_terminal_substitution(k, curr_token.get_value());
        }
    }
}

template <typename TokenType>
bool ExpressionParser<TokenType>::next_n_tokens_are(const std::vector<TokenType> &tokens, size_t skip_first_k) const
{
    // ScannerSavePoint save = this->parent_parser.scanner.save();
    Scanner<TokenType> save = this->parent_parser.scanner;
    Token<TokenType> tkn_save = this->parent_parser.current_token;

    // for (const TokenType &t : tokens)
    // {
    //     const Token<TokenType> &current = this->parent_parser.current_token;
    //     if(current)

    //     if (
    //     {
    //         // this->parent_parser.scanner.restore(save);
    //         // this->parent_parser.scanner = save;
    //         // this->parent_parser.current_token = tkn_save;
    //         // return false;
    //         end = true;
    //         break;
    //     }

    //     this->parent_parser.next_token();
    // }

    for (size_t i = 0; i < skip_first_k; i++)
    {
        if (i >= tokens.size())
        {
            break;
        }
        this->parent_parser.next_token();
    }

    Token<TokenType> &current = this->parent_parser.current_token;
    size_t i = 0;
    bool found = false;
    while (current != TokenType::T_EOF)
    {
        std::cout << "in loop, current token is " << current << std::endl;
        if (current == TokenType::T_COMMENT || current == TokenType::T_MULTILINE_COMMENT)
        {
            this->parent_parser.next_token();
            continue;
        }

        if (current == tokens[i])
        {
            i++;

            if (i == tokens.size())
            {
                found = true;
                break;
            }
        }
        else
        {
            break;
        }
        this->parent_parser.next_token();
    }

    // this->parent_parser.scanner.restore(save);
    this->parent_parser.scanner = save;
    this->parent_parser.current_token = tkn_save;
    return found;
}

template <typename TokenType>
bool ExpressionParser<TokenType>::incoming_function_call() const
{
    // if the current token is an identifier and the next token is a left parenthesis
    // then we are in a function call
    // Token<TokenType> peek = this->parent_parser.scanner.peek_token();
    // return ((this->parent_parser.current_token == TokenType::T_IDENTIFIER ||
    //          this->parent_parser.current_token == TokenType::T_ARRAY_KW) &&
    //         peek == TokenType::T_LPAREN);
    return this->next_n_tokens_are({TokenType::T_IDENTIFIER, TokenType::T_LPAREN}) ||
           this->next_n_tokens_are({TokenType::T_ARRAY_KW, TokenType::T_LPAREN});
}

template <typename TokenType>
bool ExpressionParser<TokenType>::incoming_array_subscript() const
{
    std::cout << "checking incoming array subscript" << std::endl;
    Token<TokenType> current = this->parent_parser.current_token;
    std::cout << "current token is " << current << std::endl;
    Scanner save = this->parent_parser.scanner;
    bool starts_w_dollar = current == TokenType::T_DOLLAR;

    if (starts_w_dollar)
    {
        this->parent_parser.next_token();
    }

    bool r = this->next_n_tokens_are({TokenType::T_IDENTIFIER, TokenType::T_LBRACKET});

    std::cout << "next n tokens are " << r << std::endl;

    if (starts_w_dollar)
    {
        this->parent_parser.scanner = save;
        this->parent_parser.current_token = current;
    }

    return r;
}

template <typename TokenType>
bool ExpressionParser<TokenType>::call_parent_parser(const std::string &input, const std::string &end_marker,
                                                     std::vector<Rule> *right_derivation_sequence,
                                                     DirectAccessStack<ExpressionParserStackElement> &stack, bool parent_perform_semantic, bool *loaded_token)
{
    this->parent_parser.expression_call_counter++;
    std::vector<Rule> seq;

    std::vector<Rule> *seq_ptr = right_derivation_sequence == nullptr ? nullptr : &seq;

    std::cout << "calling is_expression? with current token being " << this->parent_parser.current_token << std::endl;
    this->parent_parser.ensure_is_expression(input, seq_ptr, parent_perform_semantic);

    std::cout << "after" << std::endl;
    this->parent_parser.expression_call_counter--;

    // for (const Rule &r : seq)
    // {
    //     std::cout << "Received sequence " << r.to_string() << std::endl;
    // }

    // VectorUtils::merge<Rule>(this->leftmost_derivation_sequence, seq);
    if (right_derivation_sequence != nullptr)
    {
        std::vector<Rule> reversed = VectorUtils::reverse_copy(seq);

        VectorUtils::merge<Rule>(*right_derivation_sequence, reversed);
    }

    // for (const Rule &r : *right_derivation_sequence)
    // {
    //     std::cout << "Right derivation sequence after merge is " << r.to_string() << std::endl;
    // }

    stack.push(StackElement(new Symbol(this->expression_grammar.start_nonterminal()), StackElement::SymbolType::NONTERMINAL));

    std::cout << "current token is " << this->parent_parser.current_token << std::endl;
    std::cout << "peeked token is " << this->parent_parser.scanner.peek_token() << std::endl;
    std::cout << "end marker is " << end_marker << std::endl;

    // The check: (!knows_token || identifier) is to prevent the parser from SKIPPING a token that has not been handled yet
    // Mostly used in Python parsing

    Token<TokenType> furthest_terminal;
    try
    {
        furthest_terminal = this->get_terminal_furthest_top(stack);
    }
    catch (...)
    {
        // Just ignore
        // Normally we would assign Token::UNKNOWN to furthest_terminal, but
        // default constructor of Token already handles that
    }

    int paren_pairs = 0;
    for (const StackElement &e : stack)
    {
        if (e.is_terminal())
        {
            const Token<TokenType> *t = static_cast<const Token<TokenType> *>(e.data);
            if (*t == TokenType::T_LPAREN)
            {
                paren_pairs++;
            }
            else if (*t == TokenType::T_RPAREN)
            {
                paren_pairs--;
            }
        }
    }

    std::cout << "paren pairs is " << paren_pairs << std::endl;

    bool current_token_closing_paren =
        this->parent_parser.current_token == TokenType::T_RPAREN && paren_pairs > 0;

    std::cout << "current token is closing paren? " << current_token_closing_paren << std::endl;

    std::cout << "furthest terminal is " << furthest_terminal << std::endl;

    if (this->is_end(this->parent_parser.scanner.peek_token(), end_marker) &&
        (!this->knows_token(this->parent_parser.current_token) ||
         this->parent_parser.current_token == TokenType::T_IDENTIFIER ||
         (this->parent_parser.current_token == TokenType::T_RPAREN &&
          !current_token_closing_paren)))
    {
        this->parent_parser.next_token();
        if (loaded_token != nullptr)
        {
            std::cout << "loading next token" << std::endl;
            *loaded_token = true;
        }
        if (this->has_only_end(stack))
        {
            std::cout << "has only end" << std::endl;
            return stack.clear(); // this is return true
        }
    }
    else
    {
        std::cout << "did not load token" << std::endl;
        if (loaded_token != nullptr)
        {
            *loaded_token = false;
        }
    }

    return false;
}

static inline std::vector<Symbol> expected_end_markers(const std::string &fnction_call)
{

    size_t num_of_commas = StrUtils::occurence(fnction_call, ",");
    std::vector<Symbol> end_markers;

    for (size_t i = 0; i < num_of_commas; i++)
    {
        end_markers.push_back(",");
    }

    end_markers.push_back(")");

    return end_markers;
}

template <typename TokenType>
size_t ExpressionParser<TokenType>::occurence_of_token_inside(TokenType of, TokenType inside1,
                                                              TokenType inside2, const std::string &input,
                                                              size_t max_level) const
{

    Scanner<TokenType> s = this->parent_parser.scanner;
    Token<TokenType> t_save = this->parent_parser.current_token;

    size_t level = 0;
    size_t cnt = 0;
    bool inside = false;

    this->parent_parser.scanner.reset_content();
    this->parent_parser.scanner.set_content(input);
    this->parent_parser.next_token();

    std::cout << "token is " << this->parent_parser.current_token << std::endl;
    std::cout << "input is " << input << std::endl;

    const Token<TokenType> &t = this->parent_parser.current_token;
    while (t != TokenType::T_EOF)
    {
        if (t == of && inside && level <= max_level)
        {
            cnt++;
        }

        if (t == inside1 || t == TokenType::T_LBRACKET)
        {
            inside = true;
            level++;
        }
        else if (t == inside2 || t == TokenType::T_RBRACKET)
        {
            level--;
            if (level == 0)
            {
                inside = false;
            }
        }
        this->parent_parser.next_token();
    }

    this->parent_parser.scanner = s;
    this->parent_parser.current_token = t_save;

    return cnt;
}

template <typename TokenType>
std::string ExpressionParser<TokenType>::load_until(TokenType end_type, TokenType start_type, bool include_counter, LoadUntilAction end_action, size_t *num_loaded)
{
    std::string result;

    size_t counter = 0;

    Token<TokenType> &current = this->parent_parser.current_token;

    while (current != end_type || (include_counter && counter != 0))
    {
        if (include_counter)
        {
            if (current == start_type)
            {
                counter++;
            }
            else if (current == end_type)
            {
                counter--;
            }
        }

        if (current != TokenType::T_COMMENT && current != TokenType::T_MULTILINE_COMMENT)
        {
            result += current.get_value();
            if (num_loaded != nullptr)
            {
                (*num_loaded)++;
            }
        }

        this->parent_parser.next_token();
    }

    if (current == end_type && end_action != LoadUntilAction::NO_INCLUDE_END)
    {
        result += current.get_value();
        if (end_action == LoadUntilAction::INCLUDE_END_LOAD_NEXT)
        {
            this->parent_parser.next_token();
        }
    }

    return result;
}

template <typename TokenType>
std::string ExpressionParser<TokenType>::load_array_subscript()
{
    std::string array_subscript_input;
    while (true)
    {
        // Load the [
        array_subscript_input += this->load_until(TokenType::T_LBRACKET,
                                                  TokenType::T_LBRACKET, false,
                                                  LoadUntilAction::INCLUDE_END_LOAD_NEXT);

        // Load the content inside the brackets + ]
        array_subscript_input += this->load_until(TokenType::T_RBRACKET,
                                                  TokenType::T_LBRACKET, true,
                                                  LoadUntilAction::INCLUDE_END_NO_LOAD_NEXT);

        // Another [ incoming?
        if (!this->next_n_tokens_are({TokenType::T_LBRACKET}, 1))
        {
            break;
        }
        else
        {
            this->parent_parser.next_token();
        }
    }

    return array_subscript_input;
}

template <typename TokenType>
std::string ExpressionParser<TokenType>::load_comma_separated(TokenType start, TokenType end)
{
    std::cout << "incoming comma constructs" << std::endl;

    size_t iter_counter = 0;
    std::string comma_construct_input = load_until(start, start, false, LoadUntilAction::INCLUDE_END_LOAD_NEXT);
    // this->parent_parser.next_token();
    comma_construct_input += load_until(end, start, true, LoadUntilAction::INCLUDE_END_NO_LOAD_NEXT, &iter_counter);

    std::cout << "comma construct input is " << comma_construct_input << std::endl;

    size_t num_of_params = 0;
    if (iter_counter != 0)
    {
        size_t num_of_commas = occurence_of_token_inside(TokenType::T_COMMA, start, end, comma_construct_input);

        // std::cout << "num of commas is " << num_of_commas << std::endl;
        num_of_params = num_of_commas + 1;
    }

    // StrUtils::trim(comma_construct_input, '(', ')');

    std::cout << "comma construct input with num of params " << comma_construct_input << " " << num_of_params << std::endl;

    this->parent_parser.num_of_params = num_of_params;

    return comma_construct_input;
}

template <typename TokenType>
bool ExpressionParser<TokenType>::parent_parser_handle(const std::string &input, const Symbol &end_marker,
                                                       std::vector<Rule> *right_derivation_seq,
                                                       DirectAccessStack<ExpressionParserStackElement> &stack,
                                                       const Symbol &end_marker_when_last_param,
                                                       bool load_token_check)
{
    bool loaded_tkn = true;
    std::string save = this->parent_parser.end_marker_when_last_param;
    this->parent_parser.end_marker_when_last_param = end_marker_when_last_param;

    if (this->call_parent_parser(input, end_marker, right_derivation_seq, stack, false, &loaded_tkn))
    {
        this->parent_parser.end_marker_when_last_param = save;
        return true;
    }

    std::cout << "token after call parent parser is " << this->parent_parser.current_token << std::endl;

    this->parent_parser.end_marker_when_last_param = save;

    if (!loaded_tkn && load_token_check)
    {
        std::cout << "loaded token is false" << std::endl;
        this->parent_parser.next_token();
    }

    return false;
}

template <typename TokenType>
auto ExpressionParser<TokenType>::parent_parser_handle_comma_constructs(const Symbol &exp_end_marker, TokenType start_symbol, TokenType end_symbol, const Symbol &end_when_last_param,
                                                                        std::vector<Rule> *right_derivation_sequence,
                                                                        DirectAccessStack<ExpressionParserStackElement> &stack)
{
    // std::cout << "incoming comma constructs" << std::endl;

    // size_t iter_counter = 0;
    // std::string comma_construct_input = load_until(start_symbol, start_symbol, false, LoadUntilAction::INCLUDE_END_LOAD_NEXT);
    // // this->parent_parser.next_token();
    // comma_construct_input += load_until(end_symbol, start_symbol, true, LoadUntilAction::INCLUDE_END_NO_LOAD_NEXT, &iter_counter);

    // std::cout << "comma construct input is " << comma_construct_input << std::endl;

    // size_t num_of_params = 0;
    // if (iter_counter != 0)
    // {
    //     size_t num_of_commas = occurence_of_token_inside(TokenType::T_COMMA, start_symbol, end_symbol, comma_construct_input);

    //     // std::cout << "num of commas is " << num_of_commas << std::endl;
    //     num_of_params = num_of_commas + 1;
    // }

    // StrUtils::trim(comma_construct_input, '(', ')');

    // std::cout << "comma construct input with num of params " << comma_construct_input << " " << num_of_params << std::endl;

    // this->parent_parser.num_of_params = num_of_params;

    std::string comma_construct_input = load_comma_separated(start_symbol, end_symbol);
    StrUtils::trim(comma_construct_input, '(', ')');
    return this->parent_parser_handle(comma_construct_input, exp_end_marker, right_derivation_sequence,
                                      stack, end_when_last_param);
}

template <typename TokenType>
auto ExpressionParser<TokenType>::parent_parser_handle_function_call(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                                                     DirectAccessStack<ExpressionParserStackElement> &stack)
{
    return this->parent_parser_handle_comma_constructs(exp_end_marker,
                                                       TokenType::T_LPAREN,
                                                       TokenType::T_RPAREN, ")",
                                                       right_derivation_sequence, stack);
}

template <typename TokenType>
auto ExpressionParser<TokenType>::parent_parser_handle_array_literals(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                                                      DirectAccessStack<ExpressionParserStackElement> &stack,
                                                                      TokenType start_symbol)
{
    TokenType end_symbol = start_symbol == TokenType::T_LBRACKET ? TokenType::T_RBRACKET : TokenType::T_RBRACE;

    std::string end = end_symbol == TokenType::T_RBRACKET ? "]" : "}";

    return this->parent_parser_handle_comma_constructs(exp_end_marker,
                                                       start_symbol,
                                                       end_symbol, end,
                                                       right_derivation_sequence, stack);
}

template <typename TokenType>
auto ExpressionParser<TokenType>::parent_parser_handle_array_subscript(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                                                       DirectAccessStack<ExpressionParserStackElement> &stack)
{
    std::string array_subscript_input = load_array_subscript();

    return this->parent_parser_handle(array_subscript_input, exp_end_marker, right_derivation_sequence,
                                      stack, "]");
}

template <typename TokenType>
auto ExpressionParser<TokenType>::parent_parser_handle_id_constructs(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                                                     DirectAccessStack<ExpressionParserStackElement> &stack)
{
    const Token<TokenType> &unknown_token = this->parent_parser.current_token;
    std::string unknown_input;

    while (!this->is_end(unknown_token, exp_end_marker) &&
           (!this->knows_token(unknown_token) || unknown_token == TokenType::T_IDENTIFIER) &&

           unknown_token != TokenType::T_AS && unknown_token != TokenType::T_LPAREN &&
           unknown_token != TokenType::T_LBRACKET)
    // while (true)
    {
        if (unknown_token != TokenType::T_COMMENT && unknown_token != TokenType::T_MULTILINE_COMMENT)
        {
            unknown_input += unknown_token.get_value();
        }

        Token<TokenType> peek = this->parent_parser.scanner.peek_token();

        if (!this->is_end(peek, exp_end_marker))
        {
            this->parent_parser.next_token();
        }
        else
        {
            break;
        }
    }

    std::cout << "unknown input is " << unknown_input << std::endl;

    std::string end_mrkr_when_last;
    bool check_for_loaded_token = false;
    if (unknown_token == TokenType::T_LPAREN)
    {

        unknown_input +=
            this->load_comma_separated(TokenType::T_LPAREN, TokenType::T_RPAREN);

        std::cout << "peek token is " << this->parent_parser.scanner.peek_token() << std::endl;
        // if (!this->is_end(this->parent_parser.scanner.peek_token(), exp_end_marker))
        // {
        //     std::cout << "not end " << this->parent_parser.scanner.peek_token() << std::endl;

        //     this->parent_parser.next_token();
        // }
        // this->parent_parser.end_marker_when_last_param = ")";
        end_mrkr_when_last = ")";
        check_for_loaded_token = true;
    }
    else if (unknown_token == TokenType::T_LBRACKET)
    {
        // array subscript
        unknown_input += load_array_subscript();

        if (!this->is_end(this->parent_parser.scanner.peek_token(), exp_end_marker))
        {
            this->parent_parser.next_token();
        }
        // this->parent_parser.end_marker_when_last_param = "]";
        end_mrkr_when_last = "]";
    }

    std::cout << "unknown input after load is " << unknown_input << std::endl;
    std::cout << "curr token is " << this->parent_parser.current_token << std::endl;

    StrUtils::trim(unknown_input, '(', ')');

    return this->parent_parser_handle(unknown_input, exp_end_marker, right_derivation_sequence,
                                      stack, end_mrkr_when_last, check_for_loaded_token);
}

template <typename TokenType>
void ExpressionParser<TokenType>::precedence_analysis(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence)
{
    std::cout << "Parsing expression with end marker `" << exp_end_marker << "`" << std::endl;
    const Token<TokenType> &curr_token = this->parent_parser.current_token;
    // this->parent_parser.next_token(); // Simulate reading the next token
    const PrecedenceTable &prec_table = this->precedence_table;
    const Symbol shifter = "<";
    // prec_table.print();
    DirectAccessStack<StackElement> stack(cleanup<TokenType>);
    // const Symbol &start_symbol = this->expression_grammar.start_nonterminal();
    stack.push(StackElement(&exp_end_marker, StackElement::SymbolType::END_MARKER));
    print_stack(stack);
    Symbol b;

    unsigned opening_parenthesis_cnt = 0;

    do
    {
        // if (curr_token == TokenType::T_DEDENT || curr_token == TokenType::T_INDENT)
        // {
        //     this->parent_parser.next_token();
        //     continue;
        // }
        std::cout << "current token at start bottom-up parsing is " << curr_token << std::endl;

        if (this->parent_parser.current_token == TokenType::T_COMMENT ||
            this->parent_parser.current_token == TokenType::T_MULTILINE_COMMENT)
        {
            Comment c(this->parent_parser.current_token.get_value(), this->parent_parser.current_token == TokenType::T_MULTILINE_COMMENT);

            this->parent_parser.semantic_analyzer.handle_comment(c);
            std::cout << "skipping comment" << std::endl;
            std::cout << "end marker is " << exp_end_marker << std::endl;
            this->parent_parser.next_token();
            continue;
        }

        if (incoming_function_call())
        {
            // Function calls
            bool should_end = this->parent_parser_handle_function_call(exp_end_marker, right_derivation_sequence, stack);
            if (should_end)
            {
                stack.clear();
                return;
            }

            continue;
        }
        else if (curr_token == TokenType::T_LBRACKET || curr_token == TokenType::T_LBRACE)
        {
            // Array literals

            // Skip the left bracket
            TokenType start_symbol = curr_token.get_type();

            bool should_end = this->parent_parser_handle_array_literals(exp_end_marker,
                                                                        right_derivation_sequence,
                                                                        stack, start_symbol);

            if (should_end)
            {
                stack.clear();
                return;
            }

            continue;
        }
        else if (this->incoming_array_subscript())
        {
            std::cout << "incoming array subscript" << std::endl;
            // Array subscripts
            bool should_end = this->parent_parser_handle_array_subscript(exp_end_marker,
                                                                         right_derivation_sequence,
                                                                         stack);
            if (should_end)
            {
                stack.clear();
                return;
            }

            continue;
        }

        else if ((!this->knows_token(curr_token) || curr_token == TokenType::T_IDENTIFIER) && !is_end(curr_token, exp_end_marker))
        {
            // Identifiers, object chains

            std::cout << "incoming identifier" << std::endl;

            bool should_end = this->parent_parser_handle_id_constructs(exp_end_marker, right_derivation_sequence,
                                                                       stack);

            if (should_end)
            {
                stack.clear();
                return;
            }

            continue;
        }

        Symbol a; // row
        Token<TokenType> nearest_top;
        bool is_end_marker = false;
        try
        {
            print_stack(stack);
            // if exception gets thrown that means that the stack contains only the end marker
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
        // std::cout << "current token is " << current_token << std::endl;
        std::cout << "current token is " << *current_token << std::endl;
        b = this->token_to_precedence_key(*current_token); // column
        std::cout << "b is " << b << std::endl;
        std::cout << "b is end marker? " << (b == exp_end_marker) << std::endl;
        std::cout << "exp end marker is " << exp_end_marker << std::endl;
        transform_b(b, exp_end_marker, opening_parenthesis_cnt);

        if (b == ":=" && opening_parenthesis_cnt == 0)
        {
            stack.clear();
            throw SyntaxError("Walrus operator `:=` must be enclosed in parentheses");
        }

        std::cout << "a: " << a << " b: " << b << std::endl;
        if (!prec_table.has_row(a) || !prec_table.has_col(b))
        {
            // std::cerr << "Expression parser: No operation defined for " << a << " and " << b << std::endl;
            stack.clear();
            throw SyntaxError("Expression parser: No operation defined for " + a + " and " + b + ", at position " + this->parent_parser.scanner.get_current_position());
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

            stack.push(StackElement(current_token, StackElement::SymbolType::TERMINAL));
            // print_stack(stack);
            this->parent_parser.next_token();
            break;
        }
        case PrecedenceTableOperation::SHIFT:
        {
            // replace a for a< && push(b) && read next token
            StackElement before = is_end_marker ? StackElement(&exp_end_marker, StackElement::SymbolType::END_MARKER)
                                                : StackElement(&nearest_top, StackElement::SymbolType::TERMINAL);
            bool b = stack.insert_before(StackElement(&shifter, StackElement::SymbolType::SHIFTER), before);
            if (!b)
            {
                // std::cerr << "Expression parser: Error inserting shifter" << std::endl;

                stack.clear();
                throw GeneralError("Expression parser: Error inserting shifter");
            }
            stack.push(StackElement(current_token, StackElement::SymbolType::TERMINAL));
            // print_stack(stack);
            this->parent_parser.next_token();
            std::cout << "loaded next token after shift, being " << this->parent_parser.current_token << std::endl;
            break;
        }

        case PrecedenceTableOperation::REDUCE:
            try
            {
                delete current_token;
                // if <y on top of stack, then find rule r: X -> Y, where X is the _highest_ nonterminal AND Y derives y
                // print_stack(stack);
                std::vector<StackElement> str_on_stack = stack.elements_before_first(StackElement(&shifter, StackElement::SymbolType::SHIFTER), false);
                // either there is no string y or there is no < on the stack
                if (str_on_stack.size() == 0)
                {
                    // std::cerr << "Expression parser: No string y or no < on the stack" << std::endl;
                    stack.clear();
                    throw SyntaxError("Expression parser: No string to reduce");
                }

                // find the topmost rule that derives y
                VectorUtils::reverse_in_place<StackElement>(str_on_stack);
                GrammarString str = this->stack_str_to_rhs(str_on_stack);

                // print GrammarString
                std::cout << "GrammarString is ";
                for (const std::string &s : str)
                {
                    std::cout << s << " ";
                }

                std::vector<Rule> seq;
                Rule topmost = this->topmost_rule(str, right_derivation_sequence);

                for (const Rule &r : seq)
                {
                    std::cout << "topmost rule seq is " << r.to_string() << std::endl;
                }

                // VectorUtils::merge<Rule>(*right_derivation_sequence, VectorUtils::reverse_copy(seq));

                this->apply_terminal_substitutions(right_derivation_sequence, nearest_top);

                // std::cout << std::endl;
                // for (const Rule &r : *right_derivation_sequence)
                // {
                //     std::cout << "right der is now " << r.to_string() << std::endl;
                // }
                std::cout << "Topmost rule is " << topmost.to_string() << std::endl;

                // +1 because we want to remove the shifter as well
                stack.pop(str_on_stack.size() + 1);
                // stack.push(topmost.get_lhs());
                Symbol *lhs = new Symbol(topmost.get_lhs());
                stack.push(StackElement(lhs, StackElement::SymbolType::NONTERMINAL));
                // print_stack(stack);
                break;
            }
            catch (const std::runtime_error &e)
            {
                // std::cerr << "Expression parser: " << e.what() << std::endl;
                stack.clear();
                throw SyntaxError(e.what());
            }

        case PrecedenceTableOperation::NONE:
        {
            // error
            // std::cerr << "Expression parser: No operation defined for " << a << " and " << b << std::endl;

            stack.clear();
            throw SyntaxError("Expression parser: No operation defined for " + a + " and " + b + ", at position " + this->parent_parser.scanner.get_current_position());
        }

        default:
            // should not happen
            // std::cerr << "Expression parser: Unexpected error" << std::endl;
            stack.clear();
            throw GeneralError("Expression parser: Unexpected error");
        }

    } while (!(b == Grammar::EXP_END_MARKER_PLACEHOLDER && this->has_only_end(stack)));

    stack.clear();
}

template <typename TokenType>
void ExpressionParser<TokenType>::parse_expression(const Symbol &exp_end_marker, bool perform_semantic, std::vector<Rule> *existing_seq)
{
    static std::vector<Rule> right_derivation_sequence;
    std::vector<Rule> seq;
    // cleanup
    this->precedence_analysis(exp_end_marker, &seq);

    std::cout
        << "obtained sequence is " << std::endl;
    std::cout << "call count is " << this->parent_parser.expression_call_counter << std::endl;
    std::cout << "--------------------------------------------" << std::endl;
    for (const Rule &r : seq)
    {
        std::cout << r.to_string() << std::endl;
    }
    std::cout << "--------------------------------------------" << std::endl;

    // std::cout << "right deriv seq after precedence analysis is " << std::endl;
    // std::cout << "--------------------------------------------" << std::endl;
    // for (const Rule &r : right_derivation_sequence)
    // {
    //     std::cout << r.to_string() << std::endl;
    // }
    // std::cout << "end of right deriv seq" << std::endl;
    // std::cout << "--------------------------------------------" << std::endl;

    // static std::vector<Rule> final_sequence;

    std::vector<Rule> right_side_reversed = VectorUtils::reverse_copy(seq);

    // for (const Rule &r : right_side_reversed)
    // {
    //     std::cout << "right side reversed is " << r.to_string() << std::endl;
    // }

    VectorUtils::merge<Rule>(
        existing_seq == nullptr ? right_derivation_sequence : *existing_seq, right_side_reversed);

    if (perform_semantic)
    {

        std::cout << "--------------------------------------------" << std::endl;
        std::cout << "performing semantic on right derivation sequence" << std::endl;
        for (const Rule &r : right_derivation_sequence)
        {
            this->parent_parser.semantic_analyzer.semantic_analysis(r);
        }
        std::cout << "--------------------------------------------" << std::endl;

        // // final_sequence.clear();
        // if (existing_seq != nullptr)
        right_derivation_sequence.clear();
        // }
    }

    // for (const Rule &r : this->leftmost_derivation_sequence)
    // {
    //     std::cout << "and leftmost derivation is " << r.to_string() << std::endl;
    //     // this->parent_parser.semantic_analyzer.semantic_build_ast(r);
    // }
    // std::cout << "leftmost sequence is " << std::endl;
    // for (const Rule &r : this->leftmost_derivation_sequence)
    // {
    //     std::cout << r.to_string() << std::endl;
    // }
}

template <typename TokenType>
ExpressionParser<TokenType>::~ExpressionParser()
{
}
