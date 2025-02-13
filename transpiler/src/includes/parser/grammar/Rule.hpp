#pragma once
#include <string>
#include <vector>

class Rule
{
    std::string lhs;
    std::vector<std::string> rhs;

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

    void apply_on(std::vector<std::string> &rhs, const size_t n = SIZE_T_MAX) const;

};
