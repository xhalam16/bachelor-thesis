#include "semantics/symtable/SymbolTable.hpp"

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
    return this->table.at(name);
}

const SymtableElement &SymbolTable::get_symbol(const std::string &name) const
{
    return this->table.at(name);
}

// Returns false if the symbol already exists
void SymbolTable::add_symbol(const std::string &name, const SymtableElement &symbol)
{
    if (this->entry_exists(name))
    {
        throw std::runtime_error("Symbol " + name + " already exists");
    }
    this->table[name] = symbol;
}

void SymbolTable::print(std::ostream &os) const
{
    os << "------------------ Symbol Table ------------------" << std::endl;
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
        throw std::runtime_error("Could not open file " + fpath);
    }

    this->print(file);

    file.close();
}

bool SymbolTable::function_exists(const std::string &name) const
{
    return this->entry_exists(name) && this->table.at(name).symbol_type.is_function();
}

void SymbolTable::add_func(const std::string &name, const DataType &return_type, SymbolTable *table, AccessSpecifier access_spec)
{
    SymbolType symbolType(SymbolType::SymbolTypeEnum::FUNCTION, new FunctionSymbolData(table));
    SymtableElement elem(symbolType, return_type);
    if (access_spec != AccessSpecifier::UNUSED)
    {
        elem.access_specifier = access_spec;
    }

    this->add_symbol(name, elem);
}

void SymbolTable::add_var(const std::string &name, const DataType &type, AccessSpecifier access_spec)
{
    SymbolType symbolType(SymbolType::SymbolTypeEnum::VARIABLE);
    SymtableElement elem(symbolType, type);
    if (access_spec != AccessSpecifier::UNUSED)
    {
        elem.access_specifier = access_spec;
    }

    this->add_symbol(name, elem);
}

void SymbolTable::add_var(const std::string &name, const std::unordered_set<DataType> &types, AccessSpecifier access_spec)
{
    const DataType &first = *types.begin();
    this->add_var(name, DataType(first), access_spec);

    SymtableElement &elem = this->get_symbol(name);

    elem.add_data_types(types);
}

void SymbolTable::add_func_parameter(const std::string &func_name, const std::string &param_name, bool is_method)
{
    const std::string subject = is_method ? "Method" : "Function";
    if (!this->function_exists(func_name))
    {
        throw std::runtime_error(subject + " " + func_name + " does not exist");
    }

    SymtableElement &elem = this->get_symbol(func_name);
    if (!elem.symbol_type.is_function())
    {
        throw std::runtime_error(subject + " " + func_name + " is not a function");
    }

    FunctionSymbolData *func_data = static_cast<FunctionSymbolData *>(elem.symbol_type.data);
    if (func_data == nullptr)
    {
        throw std::runtime_error(subject + " " + func_name + " has no data");
    }

    if (!func_data->add_parameter(FunctionSymbolData::FunctionParameter(param_name)))
    {
        throw std::runtime_error("Parameter " + param_name + " already exists in " + subject + " " + func_name);
    }
}

void SymbolTable::add_reference(const std::string &name, SymtableElement *reference)
{
    SymbolType symbolType(SymbolType::SymbolTypeEnum::GLOBAL_REF, new GlobalRefSymbolData(reference));
    SymtableElement elem(symbolType, DataType(DataType::DataTypeEnum::UNUSED));
    this->add_symbol(name, elem);
}

SymbolTable::Type SymbolTable::get_type() const
{
    return SymbolTable::Type::LOCAL;
}
