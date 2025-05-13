/**
 * @file ClassSymbolTable.hpp
 * @brief Header file for the ClassSymbolTable class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include "core/SymbolTable.hpp"
#include <utility>

// Stores class methods and member variables
/**
 * @class ClassSymbolTable
 * @extends SymbolTable
 *
 * @brief ClassSymbolTable is a subclass of SymbolTable that represents a symbol table for a class.
 */
class ClassSymbolTable : public SymbolTable
{

    ClassSymbolTable *parent; // for inheritance

    const std::string class_name;

public:
    ClassSymbolTable(const std::string &class_name, ClassSymbolTable *parent = nullptr);

    ClassSymbolTable *get_parent() const;

    void set_parent(ClassSymbolTable *parent);

    const std::string &get_class_name() const;

    void add_class_variable(const std::string &var_name, AccessSpecifier access_specifier, const std::unordered_set<DataType> &data_types);

    void add_method(const std::string &method_name, AccessSpecifier access_spec, FunctionSymbolTable *function_symbol_table, const DataType &return_type = DataType(DataType::DataTypeEnum::VOID));

    void add_method(const std::string &method_name, AccessSpecifier access_spec,
                    FunctionSymbolTable *function_symbol_table,
                    const std::vector<FunctionSymbolData::FunctionParameter> &parameters,
                    const DataType &return_type = DataType(DataType::DataTypeEnum::VOID));

    void add_method_parameter(const std::string &method_name, const std::string &param_name, const std::unordered_set<DataType> &data_types);

    FunctionSymbolTable *get_method_symbol_table(const std::string &method_name) const;

    virtual bool variable_exists(const std::string &name) const override;

    virtual bool function_exists(const std::string &name) const override;

    bool member_exists(const std::string &name) const;

    // Does not check parent
    bool own_member_exists(const std::string &name) const;

    virtual SymtableElement &get_symbol(const std::string &name) override;

    virtual const SymtableElement &get_symbol(const std::string &name) const override;

    const SymtableElement &get_own_symbol(const std::string &name) const;

    bool member_accessible(const std::string &name, bool call_within_class) const;

    std::vector<std::pair<std::string, const SymtableElement *>>
    get_all_class_variables() const;

    void change_access_specifier(const std::string &name, AccessSpecifier new_access_specifier);

    using SymbolTable::print;

    virtual void print(std::ostream &os = std::cout) const override;

    virtual Type get_type() const override;

    virtual ~ClassSymbolTable() override;
};
