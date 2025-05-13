/**
 * @file ClassSymbolTable.cpp
 * @brief Implementation file for the ClassSymbolTable class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#include "semantics/symtable/ClassSymbolTable.hpp"
#include "semantics/symtable/FunctionSymbolTable.hpp"
#include "exceptions/Exceptions.hpp"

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
        this->add_var(var_name, data_types, access_specifier, true);
    }
    catch (...)
    {
        throw NameError("Class variable " + var_name + " in class " + this->class_name + " already exists");
    }
}

void ClassSymbolTable::add_method(const std::string &method_name, AccessSpecifier access_spec, FunctionSymbolTable *function_symbol_table, const DataType &return_type)
{
    // TODO: parameters
    try
    {
        this->add_func(method_name, return_type, function_symbol_table, access_spec);
    }
    catch (...)
    {
        throw RedefinitionError("Method " + method_name + " in class " + this->class_name + " already exists");
    }
}

void ClassSymbolTable::add_method(const std::string &method_name, AccessSpecifier access_spec,
                                  FunctionSymbolTable *function_symbol_table,
                                  const std::vector<FunctionSymbolData::FunctionParameter> &parameters,
                                  const DataType &return_type)
{
    this->add_method(method_name, access_spec, function_symbol_table, return_type);

    for (const FunctionSymbolData::FunctionParameter &param : parameters)
    {
        this->add_method_parameter(method_name, param.name, param.data_types);
    }
}

void ClassSymbolTable::add_method_parameter(const std::string &method_name, const std::string &param_name, const std::unordered_set<DataType> &data_types)
{
    this->add_func_parameter(method_name, param_name, data_types);

    FunctionSymbolTable *method_table = this->get_method_symbol_table(method_name);
    // method_table->add_var(param_name, data_types, AccessSpecifier::UNUSED, true);
    method_table->add_parameter(param_name, data_types);
}

void ClassSymbolTable::print(std::ostream &os) const
{
    os << "------------------ Class (" << this->class_name << ") Symbol Table";
    if (this->parent != nullptr)
    {
        os << " with Parent: " << this->parent->get_class_name();
    }
    os << " ------------------" << std::endl;

    // for (const auto &entry : this->table)
    // {
    //     os << entry.first << " : " << entry.second << std::endl;
    // }

    // os << "-------------------------------------------------" << std::endl;
    // os << std::endl;
    SymbolTable::print(os);
}

SymbolTable::Type ClassSymbolTable::get_type() const
{
    return SymbolTable::Type::CLASS;
}

FunctionSymbolTable *ClassSymbolTable::get_method_symbol_table(const std::string &method_name) const
{
    const SymtableElement &method = this->get_symbol(method_name);

    if (!method.symbol_type.is_function())
    {
        throw TypeError("Symbol " + method_name + " in class " + this->class_name + " is not a method");
    }

    FunctionSymbolData *data = static_cast<FunctionSymbolData *>(method.symbol_type.data);

    return data->get_function_symbol_table();
}

bool ClassSymbolTable::variable_exists(const std::string &name) const
{
    if (this->entry_exists(name))
    {
        return SymbolTable::variable_exists(name);
    }

    if (this->parent != nullptr)
    {
        return this->parent->variable_exists(name);
    }

    return false;
}

bool ClassSymbolTable::function_exists(const std::string &name) const
{
    if (this->entry_exists(name))
    {
        return SymbolTable::function_exists(name);
    }

    if (this->parent != nullptr)
    {
        return this->parent->function_exists(name);
    }

    return false;
}

bool ClassSymbolTable::member_exists(const std::string &name) const
{
    return this->variable_exists(name) || this->function_exists(name);
}

bool ClassSymbolTable::own_member_exists(const std::string &name) const
{
    return this->entry_exists(name);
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

    throw NameError("Symbol " + name + " not found in class " + this->class_name);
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

    throw NameError("Symbol " + name + " not found in class " + this->class_name);
}

const SymtableElement &ClassSymbolTable::get_own_symbol(const std::string &name) const
{
    return SymbolTable::get_symbol(name);
}

bool ClassSymbolTable::member_accessible(const std::string &name, bool call_within_class) const
{
    // return this->member_exists(name) && (call_within_class || this->get_symbol(name).access_specifier == AccessSpecifier::PUBLIC);
    if (!this->member_exists(name))
    {
        return false;
    }

    const SymtableElement &member = this->get_symbol(name);
    if (member.access_specifier == AccessSpecifier::PUBLIC)
    {
        return true;
    }
    else if (member.access_specifier == AccessSpecifier::PROTECTED)
    {
        return call_within_class;
    }
    else if (member.access_specifier == AccessSpecifier::PRIVATE)
    {
        if (!call_within_class)
        {
            return false;
        }

        try
        {
            // try to look it up without going to parent
            this->get_own_symbol(name);
        }
        catch (...)
        {
            return false;
        }

        return true;
    }

    return false;
}

std::vector<std::pair<std::string, const SymtableElement *>> ClassSymbolTable::get_all_class_variables() const
{
    std::vector<std::pair<std::string, const SymtableElement *>> class_variables;

    for (const auto &entry : this->table)
    {
        if (entry.second.symbol_type.is_variable())
        {
            class_variables.push_back({entry.first, &entry.second});
        }
    }

    return class_variables;
}

void ClassSymbolTable::change_access_specifier(const std::string &name, AccessSpecifier new_access_specifier)
{
    if (!this->entry_exists(name))
    {
        throw NameError("Symbol " + name + " not found in class " + this->class_name);
    }

    this->table[name].access_specifier = new_access_specifier;
}

ClassSymbolTable::~ClassSymbolTable()
{

    for (auto &entry : this->table)
    {
        if (entry.second.symbol_type.is_function())
        {
            FunctionSymbolData *data = static_cast<FunctionSymbolData *>(entry.second.symbol_type.data);
            delete data->get_function_symbol_table();
        }

        delete entry.second.symbol_type.data;
    }
}
