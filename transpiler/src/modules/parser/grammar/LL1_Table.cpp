/**
 * @file LL1_Table.cpp
 * @brief Implementation of the LL1_Table class
 * @see LL1_Table.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#include "parser/grammar/LL1_Table.hpp"
#include <iostream>
#include <fstream>

LL1_Table::LL1_Table(const ParsingTable &table_form)
{
    for (const auto &pair : table_form)
    {
        const std::string &non_terminal = pair.first;
        const std::map<std::string, std::vector<Rule>> &rules = pair.second;

        for (const auto &pair : rules)
        {
            const std::string &terminal = pair.first;
            const std::vector<Rule> &rule = pair.second;

            // This table assumes that the passed grammar is LL(1)
            const Rule &r = rule[0];
            this->table[non_terminal].emplace(terminal, r);
        }
    }
}

// Note: Throws an exception (std::out_of_range) if there is no rule for the given non-terminal and terminal
const Rule &LL1_Table::get_rule(const std::string &non_terminal, const std::string &terminal) const
{
    return this->get_cell(non_terminal, terminal);
}

void LL1_Table::print() const
{
    for (const auto &pair : this->table)
    {
        const std::string &non_terminal = pair.first;
        const std::map<std::string, Rule> &rules = pair.second;

        std::cout << non_terminal << ": ";
        for (const auto &pair : rules)
        {
            const std::string &terminal = pair.first;
            const Rule &r = pair.second;

            std::cout << terminal << ": " << r.to_string() << ", ";
        }
        std::cout << std::endl;
    }
}
