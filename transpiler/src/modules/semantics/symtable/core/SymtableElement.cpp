/**
 * @file SymtableElement.cpp
 * @brief Implementation of the SymtableElement and similar classes
 * @see SymtableElement.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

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

bool SymbolType::is_reference() const
{
    return this->type == SymbolTypeEnum::GLOBAL_REF;
}

// ------------------ SymtableElement ------------------

SymtableElement::SymtableElement() : symbol_type(SymbolType::SymbolTypeEnum::UNKNOWN), datatypes_unchangable(false)
{
}

SymtableElement::SymtableElement(const SymbolType &type,
                                 const DataType &data_type,
                                 const std::optional<AccessSpecifier> access_specifier,
                                 const std::optional<std::string> &value)
    : SymtableElement(type, std::unordered_set<DataType>{data_type}, access_specifier, value)
{
}

SymtableElement::SymtableElement(const SymbolType &type,
                                 const std::unordered_set<DataType> &data_types,
                                 const std::optional<AccessSpecifier> access_specifier,
                                 const std::optional<std::string> &value)
    : symbol_type(type), datatypes_unchangable(false), possible_data_types(data_types), value(value), access_specifier(access_specifier)
{
}

bool SymtableElement::is_defined() const
{
    return value.has_value();
}

void SymtableElement::add_data_type(const DataType &data_type)
{
    if (this->symbol_type.is_reference())
    {
        GlobalRefSymbolData *ref = static_cast<GlobalRefSymbolData *>(this->symbol_type.data);

        ref->get_reference()->add_data_type(data_type);
    }
    else
    {
        auto it = possible_data_types.find(data_type);
        if (it != possible_data_types.end())
        {
            if ((data_type.is_array() ||
                 data_type.is_dict()) &&
                it->array_types == nullptr && data_type.array_types != nullptr)
            {
                possible_data_types.erase(it);
            }
        }
        possible_data_types.insert(data_type);
    }
}

void SymtableElement::add_data_types(const std::unordered_set<DataType> &data_types)
{
    for (const DataType &data_type : data_types)
    {
        this->add_data_type(data_type);
    }
}

void SymtableElement::add_array_types(const std::unordered_set<DataType> &data_types)
{
    for (const DataType &possible_type : this->possible_data_types)
    {
        if (possible_type.is_array() || possible_type.is_dict())
        {
            possible_type.array_types->insert(data_types.begin(), data_types.end());
        }
    }
}

std::ostream &operator<<(std::ostream &os, const SymtableElement &element)
{
    os << "Symbol type: ";
    switch (element.symbol_type.type)
    {
    case SymbolType::SymbolTypeEnum::VARIABLE:
        os << "VARIABLE";
        break;
    case SymbolType::SymbolTypeEnum::FUNCTION:
        os << "FUNCTION";
        break;
    case SymbolType::SymbolTypeEnum::CLASS:
        os << "CLASS";
        break;
    case SymbolType::SymbolTypeEnum::FUNCTION_PARAMETER:
        os << "FUNCTION_PARAMETER";
        break;
    case SymbolType::SymbolTypeEnum::LITERAL:
        os << "LITERAL";
        break;
    case SymbolType::SymbolTypeEnum::GLOBAL_REF:
        os << "GLOBAL_REF";
        break;
    case SymbolType::SymbolTypeEnum::UNKNOWN:
        os << "UNKNOWN";
        break;
    }

    SymbolTypeData *data = element.symbol_type.data;
    if (data != nullptr)
    {
        os << " with additional data: ";
        data->print(os);
    }
    else
    {
        os << std::endl;
    }

    os << "Possible data types: ";
    for (const DataType &data_type : element.get_data_types())
    {
        os << data_type << " ";
    }
    os << std::endl;

    if (element.datatypes_unchangable)
    {
        os << " !! Data types are unchangable !!" << std::endl;
    }

    if (element.access_specifier.has_value())
    {
        set_access_specifier(element.access_specifier.value());
        os << "Access specifier: " << access_spec_to_string() << std::endl;
        os << std::endl;
    }

    if (element.value.has_value())
    {
        os << "Value: " << element.value.value() << std::endl;
    }

    return os;
}

bool SymtableElement::has_unambiguous_data_type() const
{
    return this->possible_data_types.size() == 1;
}

void SymtableElement::set_data_types(const std::unordered_set<DataType> &data_types)
{
    this->possible_data_types = data_types;
}

void SymtableElement::set_is_static_typed(bool is_static_typed)
{
    this->datatypes_unchangable = is_static_typed;
}

bool SymtableElement::is_static_typed() const
{
    return this->datatypes_unchangable;
}

const std::unordered_set<DataType> &SymtableElement::get_data_types() const
{
    if (this->symbol_type.is_reference())
    {
        GlobalRefSymbolData *ref = static_cast<GlobalRefSymbolData *>(this->symbol_type.data);
        return ref->get_reference()->get_data_types();
    }

    return this->possible_data_types;
}
