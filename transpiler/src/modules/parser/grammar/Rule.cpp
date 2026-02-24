/**
 * @file Rule.cpp
 * @brief Implementation of the Rule class
 * @see Rule.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */
#include "parser/grammar/Rule.hpp"

Rule::Rule(const std::string &lhs, const std::vector<std::string> &rhs) : lhs(lhs), rhs(rhs) {}

Rule::Rule(const Rule &other) : lhs(other.lhs), rhs(other.rhs), terminal_substitutions(other.terminal_substitutions) {}

Rule &Rule::operator=(const Rule &other)
{
    if (this == &other)
    {
        return *this;
    }

    this->lhs = other.lhs;
    this->rhs = other.rhs;
    this->terminal_substitutions = other.terminal_substitutions;
    return *this;
}

bool Rule::contains_terminal(const std::string &terminal) const
{
    return std::find(this->rhs.begin(), this->rhs.end(), terminal) != this->rhs.end();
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

    if (this->terminal_substitutions.size() > 0)
    {
        std::vector<std::string> rhs_with_substitutions = this->get_rhs_with_substitutions();
        result += " (";
        for (const std::string &symbol : rhs_with_substitutions)
        {
            result += symbol + " ";
        }
        result += ")";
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

    return false;
}

std::vector<int> Rule::nonterminal_position(const std::string &nonterminal) const
{
    std::vector<int> positions;
    for (size_t i = 0; i < this->rhs.size(); i++)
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
    size_t nonterminal_cnt = 0;
    for (size_t i = 0; i < rhs.size(); i++)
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

void Rule::add_terminal_substitution(const std::string &terminal, const std::string &value)
{
    if (!this->contains_terminal(terminal))
        return;

    this->terminal_substitutions.push_back(std::make_pair(terminal, value));
}

std::vector<std::string> Rule::get_rhs_with_substitutions() const
{
    std::vector<std::string> result;
    for (const std::string &symbol : this->rhs)
    {
        bool substituted = false;
        for (const TerminalSubstitution &substitution : this->terminal_substitutions)
        {
            if (substitution.first == symbol)
            {
                result.push_back(substitution.second);
                substituted = true;
                break;
            }
        }

        if (!substituted)
        {
            result.push_back(symbol);
        }
    }
    return result;
}

void Rule::clear_terminal_substitutions()
{
    this->terminal_substitutions.clear();
}

const std::string &Rule::get_terminal_substitution(const std::string &terminal) const
{
    for (const TerminalSubstitution &substitution : this->terminal_substitutions)
    {
        if (substitution.first == terminal)
        {
            return substitution.second;
        }
    }

    return terminal;
}

const std::string Rule::key() const
{
    std::string key = this->lhs + "->";
    if (this->rhs.empty())
    {
        key += "eps";
        return key;
    }

    key += this->rhs.front();

    for (size_t i = 1; i < this->rhs.size(); i++)
    {
        key += " " + this->rhs[i];
    }

    return key;
}

const std::string &Rule::get_lead_symbol() const
{
    return this->rhs.front();
}
