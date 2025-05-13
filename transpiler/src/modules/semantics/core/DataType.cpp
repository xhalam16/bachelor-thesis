/**
 * @file DataType.cpp
 * @brief Implementation of the DataType structure
 * @see DataType.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#include "semantics/core/DataType.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "utils/VectorUtils.hpp"
#include "semantics/core/SemanticASTactions.hpp"
#include "exceptions/Exceptions.hpp"
#include <sstream>

DataType::DataType(const DataTypeEnum &type, const std::optional<std::string> &additional_info) : type_name(type), additional_info(additional_info), array_types(nullptr)
{
}

DataType::DataType(DataType &&other) noexcept : type_name(std::move(other.type_name)),
                                                additional_info(std::move(other.additional_info)),
                                                array_types(other.array_types)
{
    other.array_types = nullptr;
}
DataType::DataType(const DataType &other) : type_name(other.type_name), additional_info(other.additional_info)
{
    if (other.array_types != nullptr)
    {
        this->array_types = new std::unordered_set<DataType>(*other.array_types);
    }
    else
    {
        this->array_types = nullptr;
    }
}

DataType::DataType() : type_name(DataTypeEnum::UNKNOWN), additional_info(std::nullopt), array_types(nullptr)
{
}

DataType &DataType::operator=(const DataType &other)
{
    if (this != &other)
    {
        this->type_name = other.type_name;
        this->additional_info = other.additional_info;

        if (this->array_types != nullptr)
        {
            delete this->array_types;
        }

        if (other.array_types != nullptr)
        {
            this->array_types = new std::unordered_set<DataType>(*other.array_types);
        }
        else
        {
            this->array_types = nullptr;
        }
    }
    return *this;
}

DataType &DataType::operator=(DataType &&other) noexcept
{
    if (this != &other)
    {
        this->type_name = std::move(other.type_name);
        this->additional_info = std::move(other.additional_info);

        if (this->array_types != nullptr)
        {
            delete this->array_types;
        }

        this->array_types = other.array_types;
        other.array_types = nullptr;
    }
    return *this;
}

bool DataType::operator==(const DataType &other) const
{
    return type_name == other.type_name && additional_info == other.additional_info;
}

std::vector<std::string> DataType::get_class_hierarchy() const
{
    if (this->type_name != DataTypeEnum::CLASS_INSTANCE)
    {
        throw GeneralError("get_class_hierarchy() called on non-class DataType");
    }

    std::vector<std::string> hierarchy;

    if (!this->additional_info.has_value())
    {
        throw GeneralError("Missing class name in DataType");
    }

    std::string current_class = this->additional_info.value();
    hierarchy.push_back(current_class);

    GlobalSymbolTable &gst = GlobalSymbolTable::get_instance();

    while (gst.class_exists(current_class))
    {
        SymtableElement &class_symbol = gst.get_symbol(current_class);
        ClassSymbolData *class_data = dynamic_cast<ClassSymbolData *>(class_symbol.symbol_type.data);
        if (class_data == nullptr)
        {
            throw GeneralError("Dynamic cast failed in get_class_hierarchy()");
        }

        ClassSymbolTable *cst = class_data->get_class_symbol_table();
        if (cst == nullptr)
        {
            throw GeneralError("ClassSymbolTable ptr is nullptr in get_class_hierarchy()");
        }

        if (cst->get_parent() == nullptr)
        {
            break;
        }

        current_class = cst->get_parent()->get_class_name();
        hierarchy.push_back(current_class);
    }

    return hierarchy;
}

std::ostream &operator<<(std::ostream &os, const DataType &dt)
{
    os << dt.to_string();
    return os;
}

std::string DataType::to_string() const
{

    std::stringstream os;
    os << "DataType: ";
    switch (this->type_name)
    {
    case DataType::DataTypeEnum::INT:
        os << "INT";
        break;
    case DataType::DataTypeEnum::FLOAT:
        os << "FLOAT";
        break;
    case DataType::DataTypeEnum::STRING:
        os << "STRING";
        break;
    case DataType::DataTypeEnum::BOOL:
        os << "BOOL";
        break;
    case DataType::DataTypeEnum::VOID:
        os << "VOID";
        break;
    case DataType::DataTypeEnum::CLASS_INSTANCE:
        os << "CLASS_INSTANCE";
        break;
    case DataType::DataTypeEnum::NIL:
        os << "NIL";
        break;
    case DataType::DataTypeEnum::ARRAY:
        os << "ARRAY";
        break;
    case DataType::DataTypeEnum::DICTIONARY:
        os << "DICTIONARY";
        break;
    case DataType::DataTypeEnum::UNUSED:
        os << "UNUSED";
        break;
    case DataType::DataTypeEnum::UNKNOWN:
        os << "UNKNOWN";
        break;
    case DataType::DataTypeEnum::ANY:
        os << "ANY";
        break;
    default:
        os << "INVALID";
        break;
    }

    if (this->additional_info.has_value())
    {
        os << " (" << this->additional_info.value() << ")";
    }

    if (this->array_types != nullptr)
    {
        os << " [";
        for (const DataType &array_type : *this->array_types)
        {
            os << array_type << ", ";
        }
        os << "]";
    }

    return os.str();
}

bool DataType::is_polymorphic_assignable(const DataType &other) const
{

    if (other.type_name != DataTypeEnum::CLASS_INSTANCE || this->type_name != DataTypeEnum::CLASS_INSTANCE)
    {
        throw GeneralError("is_polymorphic_assignable() called on non-class DataType");
    }

    if (!other.additional_info.has_value())
    {
        // Special case: left side accepts any class
        return true;
    }

    const std::string &left_side_classname = this->additional_info.value();
    const std::string &right_side_classname = other.additional_info.value();

    if (left_side_classname == right_side_classname)
    {
        return true;
    }

    std::vector<std::string> left_hierarchy = this->get_class_hierarchy();

    return VectorUtils::contains(left_hierarchy, right_side_classname);
}

std::unordered_set<DataType> DataType::from_string(const std::string &type_str, Language src_lang)
{
    if (type_str.empty())
    {
        return {};
    }

    std::unordered_set<DataType> types;
    std::vector<std::pair<std::string, DataType::DataTypeEnum>> mapping;
    std::string type_name = type_str;

    if (SemanticASTactions::is_optional_dtype(type_name))
    {
        types.insert(DataType(DataType::DataTypeEnum::NIL));
        type_name = type_name.substr(1);
    }

    if (src_lang == Language::PHP)
    {
        mapping =
            {
                {"int", DataType::DataTypeEnum::INT},
                {"float", DataType::DataTypeEnum::FLOAT},
                {"string", DataType::DataTypeEnum::STRING},
                {"bool", DataType::DataTypeEnum::BOOL},
                {"array", DataType::DataTypeEnum::ARRAY},
                {"null", DataType::DataTypeEnum::NIL},
                {"void", DataType::DataTypeEnum::VOID}};
    }
    else
    {
        if (type_name == "list|dict")
        {
            // special Python type
            types.insert(DataType(DataType::DataTypeEnum::ARRAY));
            types.insert(DataType(DataType::DataTypeEnum::DICTIONARY));
            return types;
        }
        mapping = {
            {"int", DataType::DataTypeEnum::INT},
            {"float", DataType::DataTypeEnum::FLOAT},
            {"str", DataType::DataTypeEnum::STRING},
            {"bool", DataType::DataTypeEnum::BOOL},
            {"None", DataType::DataTypeEnum::NIL},
            {"list", DataType::DataTypeEnum::ARRAY},
            {"dict", DataType::DataTypeEnum::DICTIONARY}};
    }

    bool found = false;

    for (const auto &pair : mapping)
    {
        if (type_name == pair.first)
        {
            types.insert(DataType(pair.second));
            found = true;
            break;
        }
    }

    if (!found)
    {
        if (GlobalSymbolTable::get_instance().class_exists(type_name))
        // if (true)
        {
            types.insert(DataType(DataType::DataTypeEnum::CLASS_INSTANCE, type_name));
        }
        else
        {
            throw SemanticError("Unknown data type: " + type_name);
        }
    }

    return types;
}

bool DataType::is_instance_of(const std::string &class_name) const
{
    DataType class_instance(DataType::DataTypeEnum::CLASS_INSTANCE, class_name);

    if (this->type_name != DataTypeEnum::CLASS_INSTANCE)
    {
        return false;
    }

    return this->is_polymorphic_assignable(class_instance);
}

const std::unordered_set<DataType> &DataType::get_array_types() const
{
    if (this->array_types == nullptr)
    {
        throw SemanticError("Array types not set");
    }

    return *array_types;
}

void DataType::set_array_types(const std::unordered_set<DataType> &array_types)
{
    this->array_types = new std::unordered_set<DataType>(array_types);
    // this->array_types = new std::unordered_set<DataType>();
}

std::unordered_set<DataType> DataType::datatype_any()
{

    std::unordered_set<DataType> types;
    types.insert(DataType(DataType::DataTypeEnum::INT));
    types.insert(DataType(DataType::DataTypeEnum::FLOAT));
    types.insert(DataType(DataType::DataTypeEnum::STRING));
    types.insert(DataType(DataType::DataTypeEnum::BOOL));
    types.insert(DataType(DataType::DataTypeEnum::VOID));
    types.insert(DataType(DataType::DataTypeEnum::CLASS_INSTANCE));
    return types;
}

DataType::~DataType()
{

    delete this->array_types;
}
