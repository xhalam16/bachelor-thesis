#pragma once
#include "SymbolTable.hpp"

// Stores class methods and member variables
class ClassSymbolTable : public SymbolTable
{

    ClassSymbolTable *parent; // for inheritance

    const std::string class_name;

public:
    ClassSymbolTable(const std::string &class_name, ClassSymbolTable *parent = nullptr);

    ClassSymbolTable *get_parent() const;

    void set_parent(ClassSymbolTable *parent);

    const std::string &get_class_name() const;

    void add_class_variable(const std::string &var_name, AccessSpecifier access_specifier);

    void add_method(const std::string &method_name, AccessSpecifier access_spec, SymbolTable *function_symbol_table);

    void add_method_parameter(const std::string &method_name, const std::string &param_name);

    using SymbolTable::print;

    virtual void print(std::ostream &os = std::cout) const override;

    virtual Type get_type() const override;

    virtual ~ClassSymbolTable() override = default;
};
