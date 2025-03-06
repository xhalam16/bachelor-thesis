#include "semantics/symtable/ClassSymbolTable.hpp"

ClassSymbolTable::ClassSymbolTable(const std::string &class_name, ClassSymbolTable *parent)
    : SymbolTable(), parent(parent), class_name(class_name)
{
}

ClassSymbolTable *ClassSymbolTable::get_parent() const
{
    return this->parent;
}

const std::string &ClassSymbolTable::get_class_name() const
{
    return this->class_name;
}

void ClassSymbolTable::set_parent(ClassSymbolTable *parent)
{
    this->parent = parent;
}

void ClassSymbolTable::add_class_variable(const std::string &var_name, AccessSpecifier access_specifier, const std::unordered_set<DataType> &data_types)
{
    try
    {
        this->add_var(var_name, data_types, access_specifier);
    }
    catch (...)
    {
        throw std::runtime_error("Class variable " + var_name + " in class " + this->class_name + " already exists");
    }
}

void ClassSymbolTable::add_method(const std::string &method_name, AccessSpecifier access_spec, SymbolTable *function_symbol_table)
{
    // TODO: parameters
    try
    {
        this->add_func(method_name, DataType(DataType::DataTypeEnum::UNKNOWN), function_symbol_table, access_spec);
    }
    catch (...)
    {
        throw std::runtime_error("Method " + method_name + " in class " + this->class_name + " already exists");
    }
}

void ClassSymbolTable::add_method_parameter(const std::string &method_name, const std::string &param_name)
{
    this->add_func_parameter(method_name, param_name);
}

void ClassSymbolTable::print(std::ostream &os) const
{
    os << "------------------ Class (" << this->class_name << ") Symbol Table";
    if (this->parent != nullptr)
    {
        os << " with Parent: " << this->parent->get_class_name();
    }
    os << " ------------------" << std::endl;

    for (const auto &entry : this->table)
    {
        os << entry.first << " : " << entry.second << std::endl;
    }

    os << "-------------------------------------------------" << std::endl;
    os << std::endl;
}

SymbolTable::Type ClassSymbolTable::get_type() const
{
    return SymbolTable::Type::CLASS;
}

SymbolTable *ClassSymbolTable::get_method_symbol_table(const std::string &method_name) const
{
    const SymtableElement &method = this->get_symbol(method_name);

    if (!method.symbol_type.is_function())
    {
        throw std::runtime_error("Symbol " + method_name + " in class " + this->class_name + " is not a method");
    }

    FunctionSymbolData *data = static_cast<FunctionSymbolData *>(method.symbol_type.data);

    return data->get_function_symbol_table();
}

bool ClassSymbolTable::variable_exists(const std::string &name) const
{
    if (this->entry_exists(name))
    {
        return true;
    }

    if (this->parent != nullptr)
    {
        return this->parent->variable_exists(name);
    }

    return false;
}

SymtableElement &ClassSymbolTable::get_symbol(const std::string &name)
{
    if (this->entry_exists(name))
    {
        return this->table[name];
    }

    if (this->parent != nullptr)
    {
        return this->parent->get_symbol(name);
    }

    throw std::runtime_error("Symbol " + name + " not found in class " + this->class_name);
}

const SymtableElement &ClassSymbolTable::get_symbol(const std::string &name) const
{
    if (this->entry_exists(name))
    {
        return this->table.at(name);
    }

    if (this->parent != nullptr)
    {
        return this->parent->get_symbol(name);
    }

    throw std::runtime_error("Symbol " + name + " not found in class " + this->class_name);
}

bool ClassSymbolTable::member_accessible(const std::string &name, bool call_within_class) const
{
    return this->variable_exists(name) && (call_within_class || this->get_symbol(name).access_specifier == AccessSpecifier::PUBLIC);
}
