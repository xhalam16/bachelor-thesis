#include "semantics/symtable/core/SymbolTypeData.hpp"
#include "utils/VectorUtils.hpp"

// ---------------------------- FunctionSymbolData ----------------------------
FunctionSymbolData::FunctionSymbolData(FunctionSymbolTable *function_symbol_table, const std::vector<FunctionParameter> &parameters)
    : parameters(parameters), function_symbol_table(function_symbol_table)
{
}

FunctionSymbolData::FunctionParameter::FunctionParameter(const std::string &name, const std::unordered_set<DataType> &data_types)
    : name(name), data_types(data_types)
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
        }
        os << std::endl;
    }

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
