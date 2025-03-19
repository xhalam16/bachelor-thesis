#pragma once
#include <vector>
#include <optional>
#include <string>
#include <iostream>
#include <unordered_set>
#include "semantics/core/DataType.hpp"

class ClassSymbolTable;
class FunctionSymbolTable;
struct SymtableElement;

// Empty class to be used as a base class for all SymbolData classes
class SymbolTypeData
{
public:
    virtual void print(std::ostream &os = std::cout) const = 0;

    virtual ~SymbolTypeData() = default;
};

class FunctionSymbolData : public SymbolTypeData
{
public:
    struct FunctionParameter
    {
        std::string name;
        std::unordered_set<DataType> data_types;

        bool operator==(const FunctionParameter &other) const;

        FunctionParameter(const std::string &name, const std::unordered_set<DataType> &data_types);
    };

private:
    std::vector<FunctionParameter> parameters;

    FunctionSymbolTable *function_symbol_table;

public:
    FunctionSymbolData(FunctionSymbolTable *function_symbol_table, const std::vector<FunctionParameter> &parameters = {});

    const std::vector<FunctionParameter> &get_parameters() const;

    FunctionSymbolTable *get_function_symbol_table();

    bool add_parameter(const FunctionParameter &parameter);

    virtual void print(std::ostream &os = std::cout) const override;
};

class ClassSymbolData : public SymbolTypeData
{
    ClassSymbolTable *class_symbol_table;

public:
    ClassSymbolData(ClassSymbolTable *class_symbol_table = nullptr);

    ClassSymbolTable *get_class_symbol_table();

    void set_class_symbol_table(ClassSymbolTable *class_symbol_table);

    virtual void print(std::ostream &os = std::cout) const override;
};

class GlobalRefSymbolData : public SymbolTypeData
{
    SymtableElement *reference;

public:
    GlobalRefSymbolData(SymtableElement *reference);

    SymtableElement *get_reference();

    virtual void print(std::ostream &os = std::cout) const override;
};
