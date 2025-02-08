#pragma once

#include <map>
#include "Rule.hpp"
#include "utils/Table.hpp"

using ParsingTable = std::map<std::string, std::map<std::string, std::vector<Rule>>>;
// using LL1_Table_t = std::map<std::string, std::map<std::string, Rule>>;

class LL1_Table : Table<std::string, Rule>
{
    // LL1_Table_t table;

public:
    LL1_Table(const ParsingTable &table_form);

    const Rule &get_rule(const std::string &non_terminal, const std::string &terminal) const;

    // void to_pdf(const std::string &filename) const;

    virtual void print() const override;

    virtual ~LL1_Table() noexcept override = default;
};
