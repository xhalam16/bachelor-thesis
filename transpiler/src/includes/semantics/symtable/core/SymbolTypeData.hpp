#pragma once
#include <forward_list>
#include <optional>
#include <string>

class ClassSymbolTable;

// Empty class to be used as a base class for all SymbolData classes
class SymbolTypeData
{
public:
    virtual ~SymbolTypeData() = default;
};

class FunctionSymbolData : public SymbolTypeData
{
    struct FunctionParameter
    {
        std::string name;
        std::optional<std::string> default_value;

        FunctionParameter(const std::string &name, const std::optional<std::string> &default_value = std::nullopt);
    };

    std::forward_list<FunctionParameter> parameters;

public:
    FunctionSymbolData(const std::forward_list<FunctionParameter> &parameters = {});

    const std::forward_list<FunctionParameter> &get_parameters() const;
};

class ClassSymbolData : public SymbolTypeData
{
    // Todo: place ptr to class symbol table here
    ClassSymbolTable *class_symbol_table;

public:
    ClassSymbolData(ClassSymbolTable *class_symbol_table = nullptr);

    ClassSymbolTable *get_class_symbol_table() const;

    void set_class_symbol_table(ClassSymbolTable *class_symbol_table);
};
