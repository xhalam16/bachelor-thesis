#pragma once
#include <unordered_map>
#include <string>
#include "core/SymtableElement.hpp"

class SymbolTable
{
    std::unordered_map<std::string, SymtableElement> table;

    bool entry_exists(const std::string &name) const;

    bool add_symbol(const std::string &name, const SymtableElement &symbol);

public:
    SymbolTable() = default;

    bool variable_exists(const std::string &name) const;

    bool class_exists(const std::string &name) const;

    SymtableElement &get_symbol(const std::string &name);

    bool add_variable(const std::string &name, const DataType &type);
};
