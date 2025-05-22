/**
 * @file Rule.hpp
 * @brief Header file for the Rule class
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#pragma once
#include <string>
#include <vector>
#include <limits>
#include "utils/VectorUtils.hpp"

/**
 * @class Rule
 *
 * @brief Class representing a grammar rule
 *
 * @details This class represents a grammar rule in the form of a left-hand side (LHS) and a right-hand side (RHS).
 * It provides methods to manipulate and analyze the rule.
 */
class Rule
{
    using TerminalSubstitution = std::pair<std::string, std::string>;

    std::string lhs;
    std::vector<std::string> rhs;

    // Terminal substitutions are applied from left to right
    // Usage: carrying concrete values for non-specific terminals like 'identifier', 'number', etc.
    std::vector<TerminalSubstitution> terminal_substitutions;

    bool contains_terminal(const std::string &terminal) const;

public:
    Rule(const std::string &lhs, const std::vector<std::string> &rhs);

    // Copy constructor
    Rule(const Rule &other);

    Rule &operator=(const Rule &other);

    Rule() = default;

    const std::string &get_lhs() const;

    const std::vector<std::string> &get_rhs() const;

    std::string to_string() const;

    bool epsilon_rule() const;

    bool is_recursive() const;

    bool is_recursive(std::string &recursive_nonterminal) const;

    std::vector<int> nonterminal_position(const std::string &nonterminal) const;

    void apply_on(std::vector<std::string> &rhs, const size_t n = std::numeric_limits<size_t>::max()) const;

    void add_terminal_substitution(const std::string &terminal, const std::string &value);

    void clear_terminal_substitutions();

    // this returns modified rhs
    std::vector<std::string> get_rhs_with_substitutions() const;

    const std::string &get_terminal_substitution(const std::string &terminal) const;

    const std::string key() const;

    const std::string &get_lead_symbol() const;

    template <typename... Args>
    bool is(const std::string &lhs, Args... rhs) const
    {
        std::vector<std::string> rhs_vec = {rhs...};
        std::vector<std::string> no_empty_str =
            VectorUtils::filter<std::string>(rhs_vec, [](const std::string &s)
                                             { return !s.empty(); });

        return this->lhs == lhs && this->rhs == no_empty_str;
    }
};
