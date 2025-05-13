/**
 * @file PrecedenceTable.cpp
 * @brief Implementation of the PrecedenceTable class
 * @see PrecedenceTable.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#include "parser/grammar/PrecedenceTable.hpp"
#include <iostream>

PrecedenceTable::PrecedenceTable(const std::map<std::string, std::map<std::string, PrecedenceTableOperation>> &t)
    : Table<std::string, PrecedenceTableOperation>(t)
{
}

PrecedenceTable::PrecedenceTable(const std::vector<std::string> &rows, const std::vector<std::string> &columns, const std::vector<std::vector<PrecedenceTableOperation>> &table)
    : Table<std::string, PrecedenceTableOperation>()
{
    for (size_t i = 0; i < rows.size(); i++)
    {
        for (size_t j = 0; j < columns.size(); j++)
        {
            this->set_cell(rows[i], columns[j], table[i][j]);
        }
    }
}

PrecedenceTable::PrecedenceTable(const std::vector<std::string> &rowcols, const std::vector<std::vector<PrecedenceTableOperation>> &table)
    : PrecedenceTable(rowcols, rowcols, table) {}

void PrecedenceTable::print() const
{
    std::cout << "Precedence Table" << std::endl;
    // PRINT WITH HEADERS
    std::cout << "  ";
}

const PrecedenceTableOperation &PrecedenceTable::get_operation(const std::string &terminal, const std::string &token) const
{
    return this->get_cell(terminal, token);
}
