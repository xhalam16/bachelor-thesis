#pragma once
#include <string>
#include <forward_list>
#include <optional>
#include "semantics/core/DataType.hpp"
#include "SymbolTypeData.hpp"
#include "semantics/core/AccessSpecifier.hpp"

struct SymbolType
{
    enum class SymbolTypeEnum
    {
        VARIABLE,
        FUNCTION,
        CLASS,
        FUNCTION_PARAMETER,
        LITERAL,
        UNKNOWN // for error handling
    };

    SymbolTypeEnum type;

    SymbolTypeData *data; // typically nullptr except for FUNCTION (contains SLL of parameters) and CLASS (contains ptr to class symbol table)

    SymbolType(SymbolTypeEnum type, SymbolTypeData *data = nullptr);

    bool is_variable() const;

    bool is_function() const;

    bool is_class() const;

    bool is_function_parameter() const;

    bool is_literal() const;
};

struct SymtableElement
{
    SymbolType symbol_type;

    std::vector<DataType> possible_data_types;

    std::optional<std::string> value; // Possibly useless

    std::optional<AccessSpecifier> access_specifier; // only relevant for class members

    SymtableElement();

    SymtableElement(const SymbolType &type, const DataType &data_type,
                    const std::optional<AccessSpecifier> access_specifier = std::nullopt,
                    const std::optional<std::string> &value = std::nullopt);

    bool is_defined() const;

    void add_data_type(const DataType &data_type);

    friend std::ostream &operator<<(std::ostream &os, const SymtableElement &element);
};
