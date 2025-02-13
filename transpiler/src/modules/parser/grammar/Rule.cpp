
#include "parser/grammar/Rule.hpp"

Rule::Rule(const std::string &lhs, const std::vector<std::string> &rhs) : lhs(lhs), rhs(rhs) {}

Rule::Rule(const Rule &other) : lhs(other.lhs), rhs(other.rhs) {}

Rule &Rule::operator=(const Rule &other)
{
    if (this == &other)
    {
        return *this;
    }

    this->lhs = other.lhs;
    this->rhs = other.rhs;
    return *this;
}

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

bool Rule::is_recursive() const
{
    for (const std::string &symbol : this->rhs)
    {
        if (symbol == this->lhs)
        {
            return true;
        }
    }
    return false;
}

bool Rule::is_recursive(std::string &recurisve_nonterminal) const
{
    // if the rule is recursive, recurisve_nonterminal will be set to the nonterminal that is recursive
    for (const std::string &symbol : this->rhs)
    {
        if (symbol == this->lhs)
        {
            recurisve_nonterminal = this->lhs;
            return true;
        }
    }
}

std::vector<int> Rule::nonterminal_position(const std::string &nonterminal) const
{
    std::vector<int> positions;
    for (int i = 0; i < this->rhs.size(); i++)
    {
        if (this->rhs[i] == nonterminal)
        {
            positions.push_back(i);
        }
    }
    return positions;
}

void Rule::apply_on(std::vector<std::string> &rhs, const size_t n) const
{
    // Aply this rule on MAXIMUM of n nonterminals
    // Only one step
    std::vector<std::string> new_rhs;

    // for (const std::string &symbol : rhs)
    // {
    //     if (symbol == this->lhs)
    //     {
    //         for (const std::string &s : this->rhs)
    //         {
    //             new_rhs.push_back(s);
    //         }
    //     }
    //     else
    //     {
    //         new_rhs.push_back(symbol);
    //     }
    // }

    size_t nonterminal_cnt = 0;
    for (int i = 0; i < rhs.size(); i++)
    {
        if (rhs[i] == this->lhs && nonterminal_cnt < n)
        {
            for (const std::string &s : this->rhs)
            {
                new_rhs.push_back(s);
            }
            nonterminal_cnt++;
        }
        else
        {
            new_rhs.push_back(rhs[i]);
        }

    }




    rhs = new_rhs;
}
