#pragma once
#include "SymbolTable.hpp"
// Singleton class for the global symbol table
class GlobalSymbolTable : public SymbolTable
{
    static GlobalSymbolTable *instance;

    GlobalSymbolTable() = default;

    // Delete copy constructor and assignment operator
    GlobalSymbolTable(const GlobalSymbolTable &) = delete;

    GlobalSymbolTable &operator=(const GlobalSymbolTable &) = delete;

    // Delete move constructor and assignment operator
    GlobalSymbolTable(GlobalSymbolTable &&) = delete;

    GlobalSymbolTable &operator=(GlobalSymbolTable &&) = delete;

public:
    static GlobalSymbolTable &get_instance();

    ~GlobalSymbolTable();
};
