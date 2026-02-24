/**
 * @file Table.tpp
 * @brief Template implementation for the Table class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once

#include "utils/Table.hpp"

template <typename Krow, typename V, typename Kcol>
Table<Krow, V, Kcol>::Table(const Table_t &t) : table(t)
{
}

template <typename Krow, typename V, typename Kcol>
V &Table<Krow, V, Kcol>::get_cell(const Krow &row, const Kcol &col)
{
    return this->table.at(row).at(col);
}

template <typename Krow, typename V, typename Kcol>
const V &Table<Krow, V, Kcol>::get_cell(const Krow &row, const Kcol &col) const
{
    return this->table.at(row).at(col);
}

template <typename Krow, typename V, typename Kcol>
void Table<Krow, V, Kcol>::set_cell(const Krow &row, const Kcol &col, const V &value)
{
    this->table[row][col] = value;
}

template <typename Krow, typename V, typename Kcol>
bool Table<Krow, V, Kcol>::has_row(const Krow &row) const
{
    return this->table.find(row) != this->table.end();
}

template <typename Krow, typename V, typename Kcol>
bool Table<Krow, V, Kcol>::has_col(const Kcol &col) const
{
    const Krow &first_row = this->table.begin()->first;

    return this->table.at(first_row).find(col) != this->table.at(first_row).end();
}
