#include "semantics/core/DataType.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"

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
