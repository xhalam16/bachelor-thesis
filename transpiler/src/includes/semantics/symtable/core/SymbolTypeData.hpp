/**
 * @file SymbolTypeData.hpp
 * @brief Header file for the SymbolTypeData, FunctionSymbolData, ClassSymbolData, and GlobalRefSymbolData classes
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include <vector>
#include <optional>
#include <string>
#include <iostream>
#include <unordered_set>
#include "semantics/core/DataType.hpp"
#include "utils/Utility.hpp"

class ClassSymbolTable;
class FunctionSymbolTable;
struct SymtableElement;

/**
 * @class SymbolTypeData
 * @brief Base class for symbol type data
 *
 * @note This class serves as a base for different types of symbol data, such as function and class symbols.
 */
class SymbolTypeData
{
public:
    virtual void print(std::ostream &os = std::cout) const abstract;

    virtual ~SymbolTypeData() = default;
};

/**
 * @class FunctionSymbolData
 * @brief Class for function symbol data
 *
 * @note This class contains information about function parameters and their types.
 */
class FunctionSymbolData : public SymbolTypeData
{
public:
    struct FunctionParameter
    {
        std::string name;
        std::unordered_set<DataType> data_types;

        bool is_variadic; // variadic parameters should have empty name

        bool operator==(const FunctionParameter &other) const;

        FunctionParameter(const std::string &name, const std::unordered_set<DataType> &data_types, bool is_variadic = false);

        FunctionParameter(const FunctionParameter &other);

        ~FunctionParameter() = default;
    };

private:
    std::vector<FunctionParameter> parameters;

    size_t non_variadic_count;

    // Note: Owns the function symbol table
    // However, we cannot delete it, because its forward declared
    FunctionSymbolTable *const function_symbol_table;

public:
    FunctionSymbolData(FunctionSymbolTable *function_symbol_table, const std::vector<FunctionParameter> &parameters = {});

    const std::vector<FunctionParameter> &get_parameters() const;

    std::vector<FunctionParameter> get_non_variadic_params() const;

    const FunctionParameter &get_variadic_param() const;

    FunctionSymbolTable *get_function_symbol_table();

    bool add_parameter(const FunctionParameter &parameter);

    size_t get_non_variadic_count() const;

    bool has_variadic_params() const;

    virtual void print(std::ostream &os = std::cout) const override;

    virtual ~FunctionSymbolData() override = default;
};

/**
 * @class ClassSymbolData
 * @brief Class for class symbol data
 *
 */
class ClassSymbolData : public SymbolTypeData
{
    // Note: Owns the class symbol table
    ClassSymbolTable *class_symbol_table;

public:
    ClassSymbolData(ClassSymbolTable *class_symbol_table = nullptr);

    ClassSymbolTable *get_class_symbol_table();

    void set_class_symbol_table(ClassSymbolTable *class_symbol_table);

    virtual void print(std::ostream &os = std::cout) const override;

    virtual ~ClassSymbolData() override = default;
};

/**
 * @class GlobalRefSymbolData
 * @brief Class for global reference symbol data
 *
 * @note Represents a global reference within the symbol table.
 */
class GlobalRefSymbolData : public SymbolTypeData
{
    // Does not own, therefore does not delete
    SymtableElement *const reference;

public:
    GlobalRefSymbolData(SymtableElement *reference);

    SymtableElement *get_reference();

    virtual void print(std::ostream &os = std::cout) const override;

    virtual ~GlobalRefSymbolData() override = default;
};
