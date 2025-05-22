/**
 * @file SymbolTable.cpp
 * @brief Implementation of the SymbolTable class
 * @see SymbolTable.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#include "semantics/symtable/core/SymbolTable.hpp"

bool SymbolTable::entry_exists(const std::string &name) const
{
    return this->table.find(name) != this->table.end();
}

bool SymbolTable::variable_exists(const std::string &name) const
{
    return this->entry_exists(name) && (this->table.at(name).symbol_type.is_variable() || this->table.at(name).symbol_type.is_reference());
}

SymtableElement &SymbolTable::get_symbol(const std::string &name)
{
    try
    {
        return this->table.at(name);
    }
    catch (...)
    {
        throw NameError("Undefined symbol " + name);
    }
}

const SymtableElement &SymbolTable::get_symbol(const std::string &name) const
{
    try
    {
        return this->table.at(name);
    }
    catch (...)
    {
        throw NameError("Undefined symbol " + name);
    }
}

// Returns false if the symbol already exists
void SymbolTable::add_symbol(const std::string &name, const SymtableElement &symbol)
{
    if (this->entry_exists(name))
    {
        throw RedefinitionError("Symbol " + name + " already exists");
    }
    this->table[name] = symbol;
}

void SymbolTable::print(std::ostream &os) const
{
    for (const auto &entry : this->table)
    {
        os << entry.first << " : " << entry.second << std::endl;
    }

    os << "-------------------------------------------------" << std::endl;
    os << std::endl;
}

void SymbolTable::print(const std::string &fpath) const
{

    std::ofstream file(fpath, std::ios::out | std::ios::trunc);

    if (!file.is_open())
    {
        throw GeneralError("Could not open file " + fpath);
    }

    this->print(file);

    file.close();
}

bool SymbolTable::function_exists(const std::string &name) const
{
    return this->entry_exists(name) && this->table.at(name).symbol_type.is_function();
}

void SymbolTable::add_func(const std::string &name, const DataType &return_type, FunctionSymbolTable *table, AccessSpecifier access_spec)
{
    SymbolType symbolType(SymbolType::SymbolTypeEnum::FUNCTION, new FunctionSymbolData(table));
    SymtableElement elem(symbolType, return_type);
    elem.set_is_static_typed(true);
    if (access_spec != AccessSpecifier::UNUSED)
    {
        elem.access_specifier = access_spec;
    }

    this->add_symbol(name, elem);
}

void SymbolTable::add_var(const std::string &name, const DataType &type, AccessSpecifier access_spec, bool static_typed)
{
    SymbolType symbolType(SymbolType::SymbolTypeEnum::VARIABLE);
    SymtableElement elem(symbolType, type);
    elem.set_is_static_typed(static_typed);
    if (access_spec != AccessSpecifier::UNUSED)
    {
        elem.access_specifier = access_spec;
    }

    this->add_symbol(name, elem);
}

void SymbolTable::add_var(const std::string &name, const std::unordered_set<DataType> &types, AccessSpecifier access_spec, bool static_typed)
{
    this->add_var(name, DataType(), access_spec, static_typed);

    SymtableElement &elem = this->get_symbol(name);

    elem.set_data_types(types);
}

void SymbolTable::add_func_parameter(const std::string &func_name, const std::string &param_name, const std::unordered_set<DataType> &data_types, bool is_method, bool is_variadic)
{
    const std::string subject = is_method ? "Method" : "Function";
    if (!this->function_exists(func_name))
    {
        throw NameError(subject + " " + func_name + " does not exist");
    }

    SymtableElement &elem = this->get_symbol(func_name);

    if (!elem.symbol_type.is_function())
    {
        throw TypeError(subject + " " + func_name + " is not a function");
    }

    FunctionSymbolData *func_data = static_cast<FunctionSymbolData *>(elem.symbol_type.data);
    if (func_data == nullptr)
    {
        throw GeneralError(subject + " " + func_name + " has no data");
    }

    if (!func_data->add_parameter(FunctionSymbolData::FunctionParameter(param_name, data_types, is_variadic)))
    {
        throw RedefinitionError("Parameter " + param_name + " already exists in " + subject + " " + func_name);
    }
}

// SymbolTable::Type SymbolTable::get_type() const
// {
//     return SymbolTable::Type::LOCAL;
// }
