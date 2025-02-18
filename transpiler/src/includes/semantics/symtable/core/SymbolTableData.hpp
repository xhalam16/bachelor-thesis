#pragma once
#include <string>
#include <forward_list>
#include <optional>

struct DataType
{
    enum class DataTypeEnum
    {
        INT,
        FLOAT,
        STRING,
        BOOL,
        VOID,
        CLASS_INSTANCE,
        NIL,
        UNKNOWN // for error handling
    };

    DataTypeEnum type;

    std::string additional_info; // this is only used when the type is CLASS_INSTANCE and stores the name of the class
};

// Empty class to be used as a base class for all SymbolData classes
class SymbolData
{
};

class FunctionSymbolData : public SymbolData
{
    struct FunctionParameter
    {
        std::string name;
        std::optional<std::string> defaultValue;
    };

    // Todo: parameters
    std::forward_list<FunctionParameter> parameters;
};

class ClassSymbolData : public SymbolData
{
    // Todo: place ptr to class symbol table here
};

struct SymbolType
{
    enum class SymbolTypeEnum
    {
        VARIABLE,
        FUNCTION,
        CLASS,
        FUNCTION_PARAMETER,
        LITERAL,
        UNKNOWN // for error handling
    };

    SymbolTypeEnum type;

    SymbolData *data;
};

struct SymbolTableData
{
    enum class SymbolType
    {
        VARIABLE,
        FUNCTION,
        CLASS,
        FUNCTION_PARAMETER,
        LITERAL,
        UNKNOWN // for error handling
    };

    SymbolType type;

    DataType dataType;

    std::optional<std::string> value;
};
