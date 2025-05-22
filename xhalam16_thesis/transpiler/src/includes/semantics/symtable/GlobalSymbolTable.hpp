/**
 * @file GlobalSymbolTable.hpp
 * @brief Header file for the GlobalSymbolTable class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include "core/SymbolTable.hpp"
#include "ClassSymbolTable.hpp"
#include "FunctionSymbolTable.hpp"
#include <memory>

/**
 * @class GlobalSymbolTable
 * @extends SymbolTable
 *
 * @brief GlobalSymbolTable is a subclass of SymbolTable that represents the global symbol table.
 *
 * @note This class is a singleton.
 */
class GlobalSymbolTable : public SymbolTable
{
    static std::unique_ptr<GlobalSymbolTable> instance;

    GlobalSymbolTable() = default;

    // Delete copy constructor and assignment operator
    GlobalSymbolTable(const GlobalSymbolTable &) = delete;

    GlobalSymbolTable &operator=(const GlobalSymbolTable &) = delete;

    // Delete move constructor and assignment operator
    GlobalSymbolTable(GlobalSymbolTable &&) = delete;

    GlobalSymbolTable &operator=(GlobalSymbolTable &&) = delete;

public:
    static GlobalSymbolTable &get_instance();

    bool class_exists(const std::string &name) const;

    void add_class(const std::string &class_name, ClassSymbolTable *table);

    void add_class(const std::string &class_name);

    void add_function(const std::string &func_name, FunctionSymbolTable *function_symbol_table = nullptr, const DataType &return_type = DataType(DataType::DataTypeEnum::VOID));

    void add_function(const std::string &func_name,
                      const std::vector<FunctionSymbolData::FunctionParameter> &parameters,
                      const DataType &return_type = DataType(DataType::DataTypeEnum::VOID),
                      FunctionSymbolTable *function_symbol_table = nullptr);

    void add_function(const std::string &func_name,
                      const std::vector<FunctionSymbolData::FunctionParameter> &parameters,
                      const std::unordered_set<DataType> &return_types,
                      FunctionSymbolTable *function_symbol_table = nullptr);

    void add_function_parameter(const std::string &func_name, const std::string &param_name, const std::unordered_set<DataType> &data_types, bool is_variadic = false);

    void add_function_parameter(const std::string &func_name, const FunctionSymbolData::FunctionParameter &param);

    ClassSymbolTable *get_class_symbol_table(const std::string &class_name);

    const ClassSymbolTable *get_class_symbol_table(const std::string &class_name) const;

    FunctionSymbolTable *get_function_symbol_table(const std::string &func_name);

    const FunctionSymbolTable *get_function_symbol_table(const std::string &func_name) const;

    // Bring the print(const std::string &fpath) method into the scope of this class
    // It gets hidden by the method below
    using SymbolTable::print;

    virtual void print(std::ostream &os = std::cout) const override;

    virtual Type get_type() const override;

    virtual ~GlobalSymbolTable() override;
};
