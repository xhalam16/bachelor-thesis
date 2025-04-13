#pragma once
#include "grammar/PrecedenceTable.hpp"
#include "grammar/Grammar.hpp"
#include "scanner/token/Token.hpp"
#include "utils/DirectAccessStack.hpp"
#include "core/ExpressionParserStackElement.hpp"
#include "ast/AST.hpp"
#include <stack>

template <typename TokenType>
class Parser;

template <typename TokenType>
class ExpressionParser
{
    using StackElement = ExpressionParserStackElement;

    // No enum class so it can be implicitly converted to int
    enum ExpParserAction
    {
        EXP_PARSER_ERROR = 0,
        EXP_PARSER_SUCCESS = 1,
        EXP_PARSER_CONTINUE = 2
    };

    enum class LoadUntilAction
    {
        INCLUDE_END_LOAD_NEXT,
        INCLUDE_END_NO_LOAD_NEXT,
        NO_INCLUDE_END
    };

    // Has read-only access to current_token
    Parser<TokenType> &parent_parser;

    PrecedenceTable precedence_table;

    const Grammar expression_grammar;

    // this will store all the rules that were applied to derive parts of expression
    // unknown by the expression parser - parsed by the parent parser
    std::vector<Rule> leftmost_derivation_sequence;

    Token<TokenType> get_terminal_nearest_top(const DirectAccessStack<StackElement> &stack) const;

    Token<TokenType> get_terminal_furthest_top(const DirectAccessStack<StackElement> &stack) const;

    const Rule &find_rule_with_rhs(const std::vector<std::string> &rhs, const std::vector<Rule> &rules) const;

    const Rule topmost_rule(const GrammarString &rhs, std::vector<Rule> *right_derivation_sequence = nullptr);

    std::vector<Rule> expand_recursive_rules(const GrammarString &rhs) const;

    const Symbol &token_to_precedence_key(const Token<TokenType> &token) const;

    bool has_only_end(const DirectAccessStack<StackElement> &stack) const;

    bool is_potential_rule(const Rule &r, const std::vector<std::string> &rhs) const;

    bool knows_token(const Token<TokenType> &token) const;

    bool is_end(const Token<TokenType> &token, const Symbol &end_marker) const;

    const GrammarString stack_str_to_rhs(std::vector<StackElement> &stack_str) const;

    bool precedence_analysis(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence = nullptr);

    void apply_terminal_substitutions(std::vector<Rule> *derivation_sequence, const Token<TokenType> &curr_token);

    bool next_n_tokens_are(const std::vector<TokenType> &tokens, size_t skip_first_k = 0) const;

    bool incoming_function_call() const;

    bool incoming_array_subscript() const;

    // Returns whether the syntax analysis should end
    bool call_parent_parser(const std::string &input, const std::string &end_marker, std::vector<Rule> *right_derivation_sequence, DirectAccessStack<ExpressionParserStackElement> &stack, bool parent_perform_semantic = true, bool *loaded_token = nullptr);

    size_t occurence_of_token_inside(TokenType of, TokenType inside1, TokenType inside2,
                                     const std::string &input,
                                     size_t max_level = 1) const;

    std::string load_until(TokenType end_type, TokenType start_type, bool include_counter = true,
                           LoadUntilAction end_action = LoadUntilAction::INCLUDE_END_NO_LOAD_NEXT,
                           size_t *num_loaded = nullptr);

    std::string load_array_subscript();

    std::string load_comma_separated(TokenType start, TokenType end);

    // 0 = expression parser should end with an error
    // 1 = expression parser should end with success
    // 2 = expression parser should continue
    ExpParserAction parent_parser_handle(const std::string &input, const Symbol &end_marker, std::vector<Rule> *right_derivation_seq,
                                         DirectAccessStack<ExpressionParserStackElement> &stack,
                                         const Symbol &end_marker_when_last_param,
                                         bool load_token_check = true);

    // helper function
    auto parent_parser_handle_comma_constructs(const Symbol &exp_end_marker, TokenType start_symbol, TokenType end_symbol, const Symbol &end_when_last_param,
                                               std::vector<Rule> *right_derivation_sequence,
                                               DirectAccessStack<ExpressionParserStackElement> &stack);

    auto parent_parser_handle_function_call(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                            DirectAccessStack<ExpressionParserStackElement> &stack);

    auto parent_parser_handle_array_subscript(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                              DirectAccessStack<ExpressionParserStackElement> &stack);

    auto parent_parser_handle_array_literals(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                             DirectAccessStack<ExpressionParserStackElement> &stack,
                                             TokenType start_symbol);

    auto parent_parser_handle_id_constructs(const Symbol &exp_end_marker, std::vector<Rule> *right_derivation_sequence,
                                            DirectAccessStack<ExpressionParserStackElement> &stack);

public:
    ExpressionParser(Parser<TokenType> &parent_parser, const Grammar expression_grammar,
                     const PrecedenceTable &prec_table);

    bool has_nonterminal(const std::string &symbol) const;

    bool has_terminal(const std::string &symbol) const;

    const std::string &start_nonterminal() const;

    bool parse_expression(const Symbol &end_marker, bool perform_semantic = true, std::vector<Rule> *existing_seq = nullptr);

    ~ExpressionParser();
};

#include "../templates/ExpressionParser.tpp"
