/**
 * @file FunctionSymbolTable.hpp
 * @brief Header file for the FunctionSymbolTable class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include "ClassSymbolTable.hpp"

/**
 * @class FunctionSymbolTable
 *
 * @extends SymbolTable
 *
 * @brief FunctionSymbolTable is a subclass of SymbolTable that represents a symbol table for a function.
 */
class FunctionSymbolTable : public SymbolTable
{
    const std::string function_name;

    // Note: Does not own
    ClassSymbolTable *cls;

public:
    FunctionSymbolTable(const std::string &function_name, ClassSymbolTable *cls = nullptr);

    using SymbolTable::print;

    virtual void print(std::ostream &os = std::cout) const override;

    virtual Type get_type() const override;

    void add_reference(const std::string &name, SymtableElement *reference);

    void add_parameter(const std::string &param_name, const std::unordered_set<DataType> &data_types);

    void add_parameter(const FunctionSymbolData::FunctionParameter &param);

    bool is_method() const;

    const std::string &get_function_name() const;

    std::string get_function_fullname() const;

    const ClassSymbolTable *get_class() const;

    const std::vector<FunctionSymbolData::FunctionParameter> &get_parameters() const;

    virtual ~FunctionSymbolTable() override = default;
};
