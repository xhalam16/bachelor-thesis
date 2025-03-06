#include "semantics/symtable/core/SymbolTypeData.hpp"
#include "utils/VectorUtils.hpp"

// ---------------------------- FunctionSymbolData ----------------------------
FunctionSymbolData::FunctionSymbolData(SymbolTable *function_symbol_table, const std::vector<FunctionParameter> &parameters)
    : parameters(parameters), function_symbol_table(function_symbol_table)
{
}

FunctionSymbolData::FunctionParameter::FunctionParameter(const std::string &name, const std::optional<std::string> &default_value)
    : name(name), default_value(default_value)
{
}

bool FunctionSymbolData::FunctionParameter::operator==(const FunctionParameter &other) const
{
    return this->name == other.name;
}

const std::vector<FunctionSymbolData::FunctionParameter> &FunctionSymbolData::get_parameters() const
{
    return parameters;
}

bool FunctionSymbolData::add_parameter(const FunctionParameter &parameter)
{
    if (VectorUtils::contains(this->parameters, parameter))
    {
        return false;
    }

    this->parameters.push_back(parameter);

    return true;
}

SymbolTable *FunctionSymbolData::get_function_symbol_table()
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

    os << this->parameters.front().name;
    for (size_t i = 1; i < this->parameters.size(); i++)
    {
        os << ", " << this->parameters[i].name;
    }
    os << std::endl;

    os << "and function symbol table: " << this->function_symbol_table << std::endl;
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
