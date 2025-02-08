#pragma once

#include <map>
#include "utils/Table.hpp"

enum class PrecedenceTableOperation : u_char // for efficiency
{
    SHIFT,  // <
    REDUCE, // >
    EQUAL,  // =

    NONE // \0
};

class PrecedenceTable : public Table<std::string, PrecedenceTableOperation>
{

public:
    PrecedenceTable() = default;

    explicit PrecedenceTable(const std::map<std::string, std::map<std::string, PrecedenceTableOperation>> &t);

    PrecedenceTable(const std::vector<std::string> &rows, const std::vector<std::string> &columns, const std::vector<std::vector<PrecedenceTableOperation>> &table);

    PrecedenceTable(const std::vector<std::string> &rowcols, const std::vector<std::vector<PrecedenceTableOperation>> &table);

    virtual void print() const override;

    // this only delegates to the base class
    const PrecedenceTableOperation &get_operation(const std::string &terminal, const std::string &token) const;

    virtual ~PrecedenceTable() noexcept override = default;
};
