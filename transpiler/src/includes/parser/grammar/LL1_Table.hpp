/**
 * @file LL1_Table.hpp
 * @brief Header file for the LL1_Table class
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#pragma once

#include <map>
#include "Rule.hpp"
#include "utils/Table.hpp"

using ParsingTable = std::map<std::string, std::map<std::string, std::vector<Rule>>>;

/**
 * @class LL1_Table
 *
 * @brief Class representing an LL(1) parsing table
 *
 * @details This class extends the Table class and provides methods to access and manipulate the LL(1) parsing table.
 */
class LL1_Table : Table<std::string, Rule>
{

public:
    LL1_Table(const ParsingTable &table_form);

    const Rule &get_rule(const std::string &non_terminal, const std::string &terminal) const;

    // void to_pdf(const std::string &filename) const;

    virtual void print() const override;

    virtual ~LL1_Table() noexcept override = default;
};
