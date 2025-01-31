#pragma once
#include <set>
#include <unordered_set>
#include <map>
#include "Rule.hpp"
#include "LL1_Table.hpp"

class Grammar
{

    std::set<std::string> T;
    std::set<std::string> N;
    std::string S;
    std::vector<Rule> R;

    // Stores the parsing table for the grammar, can be converted to LL(1) parsing table (only if the grammar is LL(1))
    ParsingTable table_form;

    bool expands_to_epsilon(const std::string &nonterminal, std::set<std::string> visited = std::set<std::string>()) const;

    bool empty(const std::vector<std::string> &string) const;

    std::set<std::string> first(const std::vector<std::string> &string, std::set<std::string> seen = std::set<std::string>()) const;

    std::vector<const Rule> lhs_rules(const std::string &nonterminal) const;

    void construct_table_form();

public:
    std::set<std::string> follow(const std::string &nonterminal, std::set<std::string> seen = std::set<std::string>()) const;
    static inline const std::string EPSILON = "E";

    static inline const std::string IDENTIFIER_PLACEHOLDER_TERMINAL = "identifier";

    static inline const std::string NUMBER_PLACEHOLDER_TERMINAL = "number";

    static inline const std::string STRING_PLACEHOLDER_TERMINAL = "String";

    static inline const std::string EOF_TERMINAL = "EOF";

    bool is_terminal(const std::string &symbol) const;

    bool is_non_terminal(const std::string &symbol) const;

    bool is_LL1() const;

    Grammar(const std::set<std::string> &terminals,
            const std::set<std::string> &non_terminals,
            const std::string &start_nonterminal,
            const std::vector<Rule> &rules);

    Grammar(const std::string &filename, std::string start_nonterminal);

    const std::set<std::string> &terminals() const;

    const std::set<std::string> &non_terminals() const;

    const std::string &start_nonterminal() const;

    const std::vector<Rule> &rules() const;

    const LL1_Table get_LL1_table() const;

    std::map<std::string, bool> Empty() const;

    std::map<std::string, std::set<std::string>> First() const;

    std::map<std::string, std::set<std::string>> Follow() const;

    std::map<std::string, std::set<std::string>> Predict() const;
};
