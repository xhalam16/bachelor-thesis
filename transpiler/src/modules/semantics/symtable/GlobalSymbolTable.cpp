#include "semantics/symtable/GlobalSymbolTable.hpp"

GlobalSymbolTable *GlobalSymbolTable::instance = nullptr;

GlobalSymbolTable &GlobalSymbolTable::get_instance()
{
    if (instance == nullptr)
    {
        instance = new GlobalSymbolTable();
    }

    return *instance;
}

GlobalSymbolTable::~GlobalSymbolTable()
{
    delete instance;
}
