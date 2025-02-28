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

    void next_token();

    // if ast == nullptr, then this->ast is used
    void expand_ast(const Rule &rule, Grammar::DerivationType derivation = Grammar::DerivationType::LEFTMOST, AST *ast = nullptr);

    void expand_ast(const std::vector<Rule> &derivation_sequence, Grammar::DerivationType derivation = Grammar::DerivationType::LEFTMOST, AST *ast = nullptr);

    bool predictive_analysis(const std::string &input, const std::string &start_nonterminal, const Grammar &g, std::vector<Rule> *derivation_sequence = nullptr, bool parse_expressions = true);

    void fill_symtables(const std::string &N, bool &in_function, bool &in_class);

public:
    Parser(Scanner<TokenType> &scanner, SemanticAnalyzer &semantic_analyzer, ParsingStrategy *strat);

    bool parse(const std::string &input, std::vector<Rule> *derivation_sequence = nullptr);

    bool is_expression(const std::string &input, std::vector<Rule> &derivation_sequence);

    ~Parser() noexcept;

    const std::string &determine_LL1_key(const Token<TokenType> &token) const;

    const AST &get_ast() const;
};

#include "../templates/Parser.tpp"
