#include "semantics/symtable/SymbolTable.hpp"

bool SymbolTable::entry_exists(const std::string &name) const
{
    return this->table.find(name) != this->table.end();
}

bool SymbolTable::variable_exists(const std::string &name) const
{
    return this->entry_exists(name) && this->table.at(name).symbol_type.is_variable();
}

bool SymbolTable::class_exists(const std::string &name) const
{
    return this->entry_exists(name) && this->table.at(name).symbol_type.is_class();
}

SymtableElement &SymbolTable::get_symbol(const std::string &name)
{
    return this->table.at(name);
}

// Returns false if the symbol already exists
bool SymbolTable::add_symbol(const std::string &name, const SymtableElement &symbol)
{
    if (this->entry_exists(name))
    {
        return false;
    }
    this->table[name] = symbol;

    return true;
}

bool SymbolTable::add_variable(const std::string &name, const DataType &type)
{
    SymbolType symbolType(SymbolType::SymbolTypeEnum::VARIABLE);
    SymtableElement elem(symbolType, type);

    return this->add_symbol(name, elem);
}
