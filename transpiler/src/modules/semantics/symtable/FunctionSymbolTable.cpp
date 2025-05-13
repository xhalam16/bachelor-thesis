/**
 * @file FunctionSymbolTable.cpp
 * @brief Implementation file for the FunctionSymbolTable class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#include "semantics/symtable/FunctionSymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"

FunctionSymbolTable::FunctionSymbolTable(const std::string &function_name, ClassSymbolTable *cls)
    : function_name(function_name), cls(cls)
{
}

void FunctionSymbolTable::print(std::ostream &os) const
{
    std::string fullName = cls == nullptr ? function_name : cls->get_class_name() + "::" + function_name;
    os << "------------------ Function Symbol Table (" << fullName << ") ------------------" << std::endl;
    // for (const auto &entry : this->table)
    // {
    //     os << entry.first << " : " << entry.second << std::endl;
    // }

    // os << "-------------------------------------------------" << std::endl;
    // os << std::endl;
    SymbolTable::print(os);
}

SymbolTable::Type FunctionSymbolTable::get_type() const
{
    return SymbolTable::Type::LOCAL;
}

void FunctionSymbolTable::add_reference(const std::string &name, SymtableElement *reference)
{
    SymbolType symbolType(SymbolType::SymbolTypeEnum::GLOBAL_REF, new GlobalRefSymbolData(reference));
    SymtableElement elem(symbolType, reference->possible_data_types);
    this->add_symbol(name, elem);
}

bool FunctionSymbolTable::is_method() const
{
    return cls != nullptr;
}

const std::string &FunctionSymbolTable::get_function_name() const
{
    return function_name;
}

std::string FunctionSymbolTable::get_function_fullname() const
{
    return cls == nullptr ? function_name : cls->get_class_name() + "::" + function_name;
}

void FunctionSymbolTable::add_parameter(const std::string &param_name, const std::unordered_set<DataType> &data_types)
{
    this->add_var(param_name, data_types, AccessSpecifier::UNUSED, true);
}

void FunctionSymbolTable::add_parameter(const FunctionSymbolData::FunctionParameter &param)
{
    this->add_parameter(param.name, param.data_types);
}

const ClassSymbolTable *FunctionSymbolTable::get_class() const
{
    return cls;
}

const std::vector<FunctionSymbolData::FunctionParameter> &FunctionSymbolTable::get_parameters() const
{
    const SymbolTable *table = &GlobalSymbolTable::get_instance();
    if (this->is_method())
    {
        table = this->cls;
    }

    const SymtableElement &elem = table->get_symbol(this->function_name);

    return static_cast<FunctionSymbolData *>(elem.symbol_type.data)->get_parameters();
}
