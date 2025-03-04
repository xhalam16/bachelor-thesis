#pragma once
#include <vector>
#include <optional>
#include <string>
#include <iostream>

class ClassSymbolTable;
class SymbolTable;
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
        std::optional<std::string> default_value;

        bool operator==(const FunctionParameter &other) const;

        FunctionParameter(const std::string &name, const std::optional<std::string> &default_value = std::nullopt);
    };

private:
    std::vector<FunctionParameter> parameters;

    SymbolTable *function_symbol_table;

public:
    FunctionSymbolData(SymbolTable *function_symbol_table, const std::vector<FunctionParameter> &parameters = {});

    const std::vector<FunctionParameter> &get_parameters() const;

    SymbolTable *get_function_symbol_table();

    bool add_parameter(const FunctionParameter &parameter);

    virtual void print(std::ostream &os = std::cout) const override;
};

class ClassSymbolData : public SymbolTypeData
{
    // Todo: place ptr to class symbol table here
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
