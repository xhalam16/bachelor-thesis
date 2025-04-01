#pragma once
#include "scanner/Scanner.hpp"
#include "grammar/LL1_Table.hpp"
#include "grammar/Grammar.hpp"
#include "ExpressionParser.hpp"
#include "ParsingStrategy.hpp"
#include "ast/AST.hpp"
#include "semantics/SemanticAnalyzer.hpp"
template <typename TokenType>
class Parser
{
    Scanner<TokenType> &scanner;

    Token<TokenType> current_token;

    const Grammar grammar; // This grammar must be LL(1)

    ExpressionParser<TokenType> *e_parser;

    // Expression Parser should be able to access scanner, grammars and current_token
    friend class ExpressionParser<TokenType>;

    SemanticAnalyzer &semantic_analyzer;

    size_t expression_call_counter;

    size_t num_of_params;

    const std::string default_exp_end_marker;

    std::string end_marker_when_last_param;

    void next_token();

    // if ast == nullptr, then this->ast is used
    void expand_ast(const Rule &rule, Grammar::DerivationType derivation = Grammar::DerivationType::LEFTMOST, AST *ast = nullptr);

    void expand_ast(const std::vector<Rule> &derivation_sequence, Grammar::DerivationType derivation = Grammar::DerivationType::LEFTMOST, AST *ast = nullptr);

    bool predictive_analysis(const std::string &input, const std::string &start_nonterminal, const Grammar &g, std::vector<Rule> *derivation_sequence = nullptr, bool parse_expressions = true);

    size_t count_token_type_till(TokenType type, TokenType end_type);

    std::string translate_end_marker(const Symbol &marker) const;

    std::string first_token_value_of(const std::set<Symbol> &symbols);

public:
    Parser(Scanner<TokenType> &scanner, SemanticAnalyzer &semantic_analyzer, ParsingStrategy *strat);

    bool parse(const std::string &input, std::vector<Rule> *derivation_sequence = nullptr);

    bool is_expression(const std::string &input, std::vector<Rule> *derivation_sequence, bool perform_semantic_own_rules = true);

    ~Parser() noexcept;

    const std::string &determine_LL1_key(const Token<TokenType> &token) const;

    const AST &get_ast() const;
};

#include "../templates/Parser.tpp"
