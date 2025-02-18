#pragma once
#include <unordered_map>
#include <string>
#include "core/SymbolTableData.hpp"

template <typename T>
class SymbolTable
{
    std::unordered_map<std::string, SymbolTableData> table;
};
