/**
 * @file Grammar.hpp
 * @brief Header file for the Grammar class
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#pragma once
#include <set>
#include <unordered_set>
#include <map>
#include "Rule.hpp"
#include "LL1_Table.hpp"

using Symbol = std::string;

using GrammarString = std::vector<Symbol>;

/**
 * @class Grammar
 *
 * @brief Class representing a context-free grammar
 */
class Grammar
{

    std::set<Symbol> T;
    std::set<Symbol> N;
    Symbol S;
    std::vector<Rule> R;

    // Stores the parsing table for the grammar, can be converted to LL(1) parsing table (only if the grammar is LL(1))
    ParsingTable table_form;

    bool expands_to_epsilon(const Symbol &nonterminal, std::set<Symbol> visited = std::set<Symbol>()) const;

    bool empty(const GrammarString &string) const;

    std::set<std::string> first(const GrammarString &string, std::set<Symbol> seen = std::set<Symbol>()) const;

    void construct_table_form();

public:
    enum class DerivationType
    {
        LEFTMOST,
        RIGHTMOST
    };

    std::vector<Rule> lhs_rules(const Symbol &nonterminal) const;

    static inline const Symbol EPSILON = "E";

    static inline const Symbol IDENTIFIER_PLACEHOLDER_TERMINAL = "identifier";

    static inline const Symbol NUMBER_PLACEHOLDER_TERMINAL = "number";

    static inline const Symbol STRING_PLACEHOLDER_TERMINAL = "String";

    static inline const Symbol EOF_TERMINAL = "EOF";

    static inline const Symbol EOL_TERMINAL = "EOL";

    static inline const Symbol END_MARKER = EOF_TERMINAL;

    static inline const Symbol EXP_END_MARKER_PLACEHOLDER = "END";

    static inline const Symbol INDENT_TERMINAL = "INDENT";

    static inline const Symbol DEDENT_TERMINAL = "DEDENT";

    bool is_terminal(const Symbol &symbol) const;

    bool is_non_terminal(const Symbol &symbol) const;

    bool is_LL1() const;

    Grammar(const std::set<Symbol> &terminals,
            const std::set<Symbol> &non_terminals,
            const Symbol &start_nonterminal,
            const std::vector<Rule> &rules,
            bool is_LL = true);

    Grammar(const std::string &filename, Symbol start_nonterminal,
            bool is_LL = true);

    Grammar(const Grammar &other, const Symbol &new_start_nonterminal, bool is_LL = true);

    Grammar() = default;

    const std::set<Symbol> &terminals() const;

    const std::set<Symbol> &non_terminals() const;

    const Symbol &start_nonterminal() const;

    const std::vector<Rule> &rules() const;

    const LL1_Table get_LL1_table() const;

    std::map<Symbol, bool> Empty() const;

    std::map<Symbol, std::set<Symbol>> First() const;

    std::map<Symbol, std::set<Symbol>> Follow() const;

    std::map<Symbol, std::set<Symbol>> Predict() const;
};
