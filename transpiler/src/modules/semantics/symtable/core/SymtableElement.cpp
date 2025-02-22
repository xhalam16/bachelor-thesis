#include "semantics/symtable/core/SymtableElement.hpp"

// ------------------ SymbolType ------------------
SymbolType::SymbolType(SymbolTypeEnum type, SymbolTypeData *data) : type(type), data(data)
{
}

bool SymbolType::is_variable() const
{
    return this->type == SymbolTypeEnum::VARIABLE;
}

bool SymbolType::is_function() const
{
    return this->type == SymbolTypeEnum::FUNCTION;
}

bool SymbolType::is_class() const
{
    return this->type == SymbolTypeEnum::CLASS;
}

bool SymbolType::is_function_parameter() const
{
    return this->type == SymbolTypeEnum::FUNCTION_PARAMETER;
}

bool SymbolType::is_literal() const
{
    return this->type == SymbolTypeEnum::LITERAL;
}

// ------------------ SymtableElement ------------------

SymtableElement::SymtableElement() : symbol_type(SymbolType::SymbolTypeEnum::UNKNOWN)
{
}

SymtableElement::SymtableElement(const SymbolType &type, const DataType &data_type, const std::optional<std::string> &value)
    : symbol_type(type), possible_data_types({data_type}), value(value)
{
}

bool SymtableElement::is_defined() const
{
    return value.has_value();
}

void SymtableElement::add_data_type(const DataType &data_type)
{
    this->possible_data_types.push_back(data_type);
}
