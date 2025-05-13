/**
 * @file SymbolTypeData.cpp
 * @brief Implementation of the SymbolTypeData and similar classes
 * @see SymbolTypeData.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#include "semantics/symtable/core/SymbolTypeData.hpp"
#include "utils/VectorUtils.hpp"

// ---------------------------- FunctionSymbolData ----------------------------
FunctionSymbolData::FunctionSymbolData(FunctionSymbolTable *function_symbol_table, const std::vector<FunctionParameter> &parameters)
    : parameters(parameters), function_symbol_table(function_symbol_table)
{
    this->non_variadic_count = 0;
    for (const FunctionParameter &param : parameters)
    {
        if (!param.is_variadic)
        {
            this->non_variadic_count++;
        }
    }
}

FunctionSymbolData::FunctionParameter::FunctionParameter(const std::string &name, const std::unordered_set<DataType> &data_types, bool is_variadic)
    : name(name), data_types(data_types), is_variadic(is_variadic)
{
    if (!name.empty() && is_variadic)
    {
        throw GeneralError("Variadic parameter cannot have a name, in FunctionParameter ctor");
    }
}

FunctionSymbolData::FunctionParameter::FunctionParameter(const FunctionParameter &other)
    : name(other.name), data_types(other.data_types), is_variadic(other.is_variadic)
{
}

bool FunctionSymbolData::FunctionParameter::operator==(const FunctionParameter &other) const
{
    return this->name == other.name;
}

const std::vector<FunctionSymbolData::FunctionParameter> &FunctionSymbolData::get_parameters() const
{

    return this->parameters;
}

std::vector<FunctionSymbolData::FunctionParameter> FunctionSymbolData::get_non_variadic_params() const
{
    return std::vector<FunctionParameter>(this->parameters.begin(), this->parameters.begin() + this->non_variadic_count);
}

bool FunctionSymbolData::add_parameter(const FunctionParameter &parameter)
{
    if (VectorUtils::contains(this->parameters, parameter))
    {
        return false;
    }

    this->parameters.push_back(parameter);

    if (!parameter.is_variadic)
    {
        this->non_variadic_count++;
    }

    return true;
}

FunctionSymbolTable *FunctionSymbolData::get_function_symbol_table()
{
    return function_symbol_table;
}

void FunctionSymbolData::print(std::ostream &os) const
{
    os << "Function parameters: ";
    if (parameters.empty())
    {
        os << "NONE" << std::endl;
        return;
    }

    os << std::endl;

    for (const FunctionParameter &param : parameters)
    {
        os << param.name << " : ";
        for (const DataType &dt : param.data_types)
        {
            os << dt << " ";

            if (param.is_variadic)
            {
                os << "(variadic)";
            }
        }
        os << std::endl;
    }

    os << "and function symbol table: " << this->function_symbol_table << std::endl;
}

size_t FunctionSymbolData::get_non_variadic_count() const
{
    return this->non_variadic_count;
}

bool FunctionSymbolData::has_variadic_params() const
{
    return this->non_variadic_count != this->parameters.size();
}

const FunctionSymbolData::FunctionParameter &FunctionSymbolData::get_variadic_param() const
{
    if (this->parameters.size() == 0)
    {
        throw GeneralError("get_variadic_param() called on function with no parameters");
    }

    return this->parameters.back();
}

// ---------------------------- ClassSymbolData ----------------------------

ClassSymbolData::ClassSymbolData(ClassSymbolTable *class_symbol_table)
    : class_symbol_table(class_symbol_table)
{
}

ClassSymbolTable *ClassSymbolData::get_class_symbol_table()
{
    return class_symbol_table;
}

void ClassSymbolData::set_class_symbol_table(ClassSymbolTable *class_symbol_table)
{
    this->class_symbol_table = class_symbol_table;
}

void ClassSymbolData::print(std::ostream &os) const
{
    os << "Class symbol table: " << this->class_symbol_table << std::endl;
}

// ---------------------------- GlobalRefSymbolData ----------------------------
GlobalRefSymbolData::GlobalRefSymbolData(SymtableElement *reference)
    : reference(reference)
{
}

SymtableElement *GlobalRefSymbolData::get_reference()
{
    return reference;
}

void GlobalRefSymbolData::print(std::ostream &os) const
{
    os << "Global reference: " << this->reference << std::endl;
}
