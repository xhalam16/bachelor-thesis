#include "semantics/symtable/core/SymbolTypeData.hpp"

// ---------------------------- FunctionSymbolData ----------------------------
FunctionSymbolData::FunctionSymbolData(const std::forward_list<FunctionParameter> &parameters)
    : parameters(parameters)
{
}

FunctionSymbolData::FunctionParameter::FunctionParameter(const std::string &name, const std::optional<std::string> &default_value)
    : name(name), default_value(default_value)
{
}

const std::forward_list<FunctionSymbolData::FunctionParameter> &FunctionSymbolData::get_parameters() const
{
    return parameters;
}

// ---------------------------- ClassSymbolData ----------------------------

ClassSymbolData::ClassSymbolData(ClassSymbolTable *class_symbol_table)
    : class_symbol_table(class_symbol_table)
{
}

ClassSymbolTable *ClassSymbolData::get_class_symbol_table() const
{
    return class_symbol_table;
}

void ClassSymbolData::set_class_symbol_table(ClassSymbolTable *class_symbol_table)
{
    this->class_symbol_table = class_symbol_table;
}
