
#include "parser/grammar/Rule.hpp"

Rule::Rule(const std::string &lhs, const std::vector<std::string> &rhs) : lhs(lhs), rhs(rhs) {}

Rule::Rule(const Rule &other) : lhs(other.lhs), rhs(other.rhs) {}

const std::string &Rule::get_lhs() const
{
    return this->lhs;
}

const std::vector<std::string> &Rule::get_rhs() const
{
    return this->rhs;
}

std::string Rule::to_string() const
{
    std::string result = this->lhs + " -> ";

    if (this->rhs.empty())
    {
        result += "ε";
        return result;
    }

    for (const std::string &symbol : this->rhs)
    {
        result += symbol + " ";
    }
    return result;
}

bool Rule::epsilon_rule() const
{
    return this->rhs.empty();
}
