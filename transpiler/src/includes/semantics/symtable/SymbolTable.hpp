#pragma once
#include <unordered_map>
#include <string>
#include <fstream>
#include "core/SymtableElement.hpp"

class SymbolTable
{
public:
    enum class Type
    {
        GLOBAL,
        LOCAL,
        CLASS
    };

protected:
    std::unordered_map<std::string, SymtableElement> table;
    bool entry_exists(const std::string &name) const;

    void add_symbol(const std::string &name, const SymtableElement &symbol);

    void add_func(const std::string &name, const DataType &return_type, SymbolTable *table, AccessSpecifier access_spec = AccessSpecifier::UNUSED);

    void add_func_parameter(const std::string &func_name, const std::string &param_name, bool is_method = false);

public:
    SymbolTable() = default;

    virtual bool variable_exists(const std::string &name) const;

    bool function_exists(const std::string &name) const;

    virtual SymtableElement &get_symbol(const std::string &name);

    virtual const SymtableElement &get_symbol(const std::string &name) const;

    void add_var(const std::string &name, const DataType &type, AccessSpecifier access_spec = AccessSpecifier::UNUSED);

    void add_var(const std::string &name, const std::unordered_set<DataType> &types, AccessSpecifier access_spec = AccessSpecifier::UNUSED);

    void add_reference(const std::string &name, SymtableElement *reference);

    virtual void print(std::ostream &os = std::cout) const;

    virtual Type get_type() const;

    void print(const std::string &fpath) const;

    virtual ~SymbolTable() = default;
};
