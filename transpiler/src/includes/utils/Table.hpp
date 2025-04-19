#pragma once
#include <map>
#include <string>
#include "utils/Utility.hpp"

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

#include "../templates/Table.tpp"
