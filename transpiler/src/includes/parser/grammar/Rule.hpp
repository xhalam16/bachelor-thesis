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

    Rule() = default;

    const std::string &get_lhs() const;

    const std::vector<std::string> &get_rhs() const;

    std::string to_string() const;

    bool epsilon_rule() const;
};
