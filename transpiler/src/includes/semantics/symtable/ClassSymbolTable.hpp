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

    const std::string &get_class_name() const;
};
