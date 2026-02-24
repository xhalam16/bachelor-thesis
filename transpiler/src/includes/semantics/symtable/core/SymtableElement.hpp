/**
 * @file SymtableElement.hpp
 * @brief Header file for the SymbolType and SymtableElement structures
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include <string>
#include <forward_list>
#include <optional>
#include <unordered_set>
#include "semantics/core/DataType.hpp"
#include "SymbolTypeData.hpp"
#include "semantics/core/AccessSpecifier.hpp"

/**
 * @struct SymbolType
 * @brief Structure representing the type of a symbol in the symbol table
 *
 * @note This structure is used to represent different types of symbols, such as variables, functions, classes, etc.
 */
struct SymbolType
{
    enum class SymbolTypeEnum
    {
        VARIABLE,
        FUNCTION,
        CLASS,
        FUNCTION_PARAMETER,
        LITERAL,
        GLOBAL_REF, // for global keyword
        UNKNOWN     // for error handling
    };

    SymbolTypeEnum type;

    // Typically nullptr, except for FUNCTION, CLASS and GLOBAL_REF
    SymbolTypeData *data;

    SymbolType(SymbolTypeEnum type, SymbolTypeData *data = nullptr);

    bool is_variable() const;

    bool is_function() const;

    bool is_class() const;

    bool is_function_parameter() const;

    bool is_literal() const;

    bool is_reference() const;
};

/**
 * @struct SymtableElement
 *
 * @brief Structure representing an element in the symbol table
 */
struct SymtableElement
{
    SymbolType symbol_type;

    bool datatypes_unchangable;

    std::unordered_set<DataType> possible_data_types;

    std::optional<std::string> value; // Possibly useless

    std::optional<AccessSpecifier> access_specifier; // only relevant for class members

    SymtableElement();

    SymtableElement(const SymbolType &type, const DataType &data_type,
                    const std::optional<AccessSpecifier> access_specifier = std::nullopt,
                    const std::optional<std::string> &value = std::nullopt);

    SymtableElement(const SymbolType &type, const std::unordered_set<DataType> &data_types,
                    const std::optional<AccessSpecifier> access_specifier = std::nullopt,
                    const std::optional<std::string> &value = std::nullopt);

    bool is_defined() const;

    void add_data_type(const DataType &data_type);

    void add_data_types(const std::unordered_set<DataType> &data_types);

    void set_data_types(const std::unordered_set<DataType> &data_types);

    void add_array_types(const std::unordered_set<DataType> &data_types);

    bool has_unambiguous_data_type() const;

    friend std::ostream &operator<<(std::ostream &os, const SymtableElement &element);

    void set_is_static_typed(bool is_static_typed);

    bool is_static_typed() const;

    const std::unordered_set<DataType> &get_data_types() const;
};
