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

void ClassSymbolTable::add_class_variable(const std::string &var_name, AccessSpecifier access_specifier)
{
    try
    {
        this->add_var(var_name, DataType(DataType::DataTypeEnum::UNKNOWN), access_specifier);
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
