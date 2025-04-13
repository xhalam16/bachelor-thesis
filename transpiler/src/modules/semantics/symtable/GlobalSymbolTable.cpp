#include "semantics/symtable/GlobalSymbolTable.hpp"

GlobalSymbolTable *GlobalSymbolTable::instance = nullptr;

GlobalSymbolTable &GlobalSymbolTable::get_instance()
{
    if (instance == nullptr)
    {
        instance = new GlobalSymbolTable();
    }

    return *instance;
}

GlobalSymbolTable::~GlobalSymbolTable()
{
    delete instance;
}

void GlobalSymbolTable::add_class(const std::string &class_name, ClassSymbolTable *table)
{
    DataType d(DataType::DataTypeEnum::UNUSED, class_name);

    SymbolType s(SymbolType::SymbolTypeEnum::CLASS, new ClassSymbolData(table));
    SymtableElement elem(s, d);

    try
    {
        this->add_symbol(class_name, elem);
    }
    catch (...)
    {
        throw std::runtime_error("Class " + class_name + " already exists");
    }
}

void GlobalSymbolTable::add_class(const std::string &class_name)
{
    this->add_class(class_name, new ClassSymbolTable(class_name));
}

void GlobalSymbolTable::add_function(const std::string &func_name, FunctionSymbolTable *function_symbol_table, DataType return_type)
{
    try
    {
        if (function_symbol_table == nullptr)
        {
            function_symbol_table = new FunctionSymbolTable(func_name);
        }
        this->add_func(func_name, return_type, function_symbol_table);
    }
    catch (...)
    {
        throw std::runtime_error("Function " + func_name + " already exists");
    }
}

void GlobalSymbolTable::add_function(const std::string &func_name,
                                     const std::vector<FunctionSymbolData::FunctionParameter> &parameters,
                                     DataType return_type,
                                     FunctionSymbolTable *function_symbol_table)
{
    this->add_function(func_name, function_symbol_table, return_type);

    for (const FunctionSymbolData::FunctionParameter &param : parameters)
    {
        this->add_function_parameter(func_name, param);
    }
}

void GlobalSymbolTable::add_function(const std::string &func_name,
                                     const std::vector<FunctionSymbolData::FunctionParameter> &parameters,
                                     const std::unordered_set<DataType> &return_types,
                                     FunctionSymbolTable *function_symbol_table)
{
    this->add_function(func_name, parameters, DataType(), function_symbol_table);

    SymtableElement &elem = this->get_symbol(func_name);
    elem.set_data_types(return_types);
}

bool GlobalSymbolTable::class_exists(const std::string &name) const
{
    return this->entry_exists(name) && this->get_symbol(name).symbol_type.is_class();
}

ClassSymbolTable *GlobalSymbolTable::get_class_symbol_table(const std::string &class_name)
{
    if (!this->class_exists(class_name))
    {
        throw std::runtime_error("Semantic error: Class " + class_name + " does not exist");
    }

    const SymtableElement &elem = this->get_symbol(class_name);

    if (!elem.symbol_type.is_class())
    {
        throw std::runtime_error("Semantic error: " + class_name + " is not a class");
    }

    ClassSymbolData *class_data = static_cast<ClassSymbolData *>(elem.symbol_type.data);

    if (class_data == nullptr)
    {
        throw std::runtime_error("Semantic error: Class " + class_name + " has no data");
    }

    return class_data->get_class_symbol_table();
}

const ClassSymbolTable *GlobalSymbolTable::get_class_symbol_table(const std::string &class_name) const
{
    return const_cast<GlobalSymbolTable *>(this)->get_class_symbol_table(class_name);
}

FunctionSymbolTable *GlobalSymbolTable::get_function_symbol_table(const std::string &func_name)
{
    if (!this->function_exists(func_name))
    {
        throw std::runtime_error("Semantic error: Function " + func_name + " does not exist");
    }

    SymtableElement &elem = this->get_symbol(func_name);

    if (!elem.symbol_type.is_function())
    {
        throw std::runtime_error("Semantic error: " + func_name + " is not a function");
    }

    FunctionSymbolData *func_data = static_cast<FunctionSymbolData *>(elem.symbol_type.data);

    if (func_data == nullptr)
    {
        throw std::runtime_error("Semantic error: Function " + func_name + " has no data");
    }

    return func_data->get_function_symbol_table();
}

const FunctionSymbolTable *GlobalSymbolTable::get_function_symbol_table(const std::string &func_name) const
{
    return const_cast<GlobalSymbolTable *>(this)->get_function_symbol_table(func_name);
}

void GlobalSymbolTable::print(std::ostream &os) const
{
    os << "------------------ Global Symbol Table ------------------" << std::endl;
    // for (const auto &entry : this->table)
    // {
    //     os << entry.first << " : " << entry.second << std::endl;
    // }

    // os << "-------------------------------------------------" << std::endl;
    // os << std::endl;
    SymbolTable::print(os);
}

void GlobalSymbolTable::add_function_parameter(const std::string &func_name, const std::string &param_name, const std::unordered_set<DataType> &data_types, bool is_variadic)
{
    // Adds function parameter to the vector of parameters associated with the symbol
    this->add_func_parameter(func_name, param_name, data_types, false, is_variadic);

    FunctionSymbolTable *func_table = this->get_function_symbol_table(func_name);

    // Adds parameter as a variable to the function symbol table
    if (!is_variadic)
        func_table->add_parameter(param_name, data_types);
}

void GlobalSymbolTable::add_function_parameter(const std::string &func_name, const FunctionSymbolData::FunctionParameter &param)
{
    this->add_function_parameter(func_name, param.name, param.data_types, param.is_variadic);
}

SymbolTable::Type GlobalSymbolTable::get_type() const
{
    return SymbolTable::Type::GLOBAL;
}
