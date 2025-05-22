/**
 * @file PrecedenceTable.hpp
 * @brief Header file for the PrecedenceTable class
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#pragma once

#include <map>
#include <vector>
#include "utils/Table.hpp"

/**
 * @enum PrecedenceTableOperation
 * @brief Enumeration of precedence table operations
 */
enum class PrecedenceTableOperation : u_char // for efficiency
{
    SHIFT,  // <
    REDUCE, // >
    EQUAL,  // =

    NONE // \0
};

/**
 * @class PrecedenceTable
 * @brief Class representing a precedence table for parsing expressions
 *
 * @details This class extends the Table class and provides methods to access and manipulate the precedence table.
 */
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
