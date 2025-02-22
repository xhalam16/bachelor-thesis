#include "semantics/symtable/ClassSymbolTable.hpp"

ClassSymbolTable::ClassSymbolTable(const std::string &class_name, ClassSymbolTable *parent)
    : SymbolTable(), parent(parent), class_name(class_name)
{
}

ClassSymbolTable *ClassSymbolTable::get_parent() const
{
    return this->parent;
}

const std::string &ClassSymbolTable::get_class_name() const
{
    return this->class_name;
}
