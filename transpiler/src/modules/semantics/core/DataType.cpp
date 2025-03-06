#include "semantics/core/DataType.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"
#include "utils/VectorUtils.hpp"

DataType::DataType(const DataTypeEnum &type, const std::optional<std::string> &additional_info) : type_name(type), additional_info(additional_info)
{
}

DataType::DataType(const DataType &other) : type_name(other.type_name), additional_info(other.additional_info)
{
}

bool DataType::operator==(const DataType &other) const
{
    return type_name == other.type_name && additional_info == other.additional_info;
}

std::vector<std::string> DataType::get_class_hierarchy() const
{
    if (this->type_name != DataTypeEnum::CLASS_INSTANCE)
    {
        throw std::runtime_error("get_class_hierarchy() called on non-class DataType");
    }

    std::vector<std::string> hierarchy;

    if (!this->additional_info.has_value())
    {
        throw std::runtime_error("Missing class name in DataType");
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
            throw std::runtime_error("Dynamic cast failed in get_class_hierarchy()");
        }

        ClassSymbolTable *cst = class_data->get_class_symbol_table();
        if (cst == nullptr)
        {
            throw std::runtime_error("ClassSymbolTable ptr is nullptr in get_class_hierarchy()");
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
    os << "DataType: ";
    switch (dt.type_name)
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
    default:
        os << "INVALID";
        break;
    }

    if (dt.additional_info.has_value())
    {
        os << " (" << dt.additional_info.value() << ")";
    }

    return os;
}

bool DataType::is_polymorphic_assignable(const DataType &other) const
{
    if (other.type_name != DataTypeEnum::CLASS_INSTANCE)
    {
        throw std::runtime_error("is_polymorphic_assignable() called on non-class DataType");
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
