/**
 * @file Table.hpp
 * @brief Header file for the Table class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include <map>
#include <string>
#include "utils/Utility.hpp"

/**
 * @class Table
 *
 * @brief Class for storing data in a 2D table format
 *
 * @tparam Krow Type of the row key
 * @tparam Kcol Type of the column key
 * @tparam V Type of the cell value
 *
 */
template <typename Krow, typename V, typename Kcol = Krow>
class Table
{

    using Table_t = std::map<Krow, std::map<Kcol, V>>;

protected:
    Table_t table;

    Table(const Table_t &t);

    Table() = default;

public:
    V &get_cell(const Krow &row, const Kcol &col);

    const V &get_cell(const Krow &row, const Kcol &col) const;

    void set_cell(const Krow &row, const Kcol &col, const V &value);

    bool has_row(const Krow &row) const;

    bool has_col(const Kcol &col) const;

    virtual void print() const abstract;

    virtual ~Table() noexcept = default;
};

// Include the template implementation
#include "../templates/Table.tpp"
