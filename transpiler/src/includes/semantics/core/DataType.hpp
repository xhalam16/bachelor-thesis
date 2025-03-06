#pragma once
#include <string>
#include <vector>
#include <optional>

struct DataType
{
    // uint_8 is used to save memory
    enum class DataTypeEnum : uint8_t
    {
        INT,
        FLOAT,
        STRING,
        BOOL,
        VOID,
        CLASS_INSTANCE,
        NIL,
        ARRAY,      // indexed array (or list in Python)
        DICTIONARY, // a.k.a associative array in PHP
        UNUSED,
        UNKNOWN // for error handling
    };

    DataTypeEnum type_name;

    std::optional<std::string> additional_info;

    DataType(const DataTypeEnum &type, const std::optional<std::string> &additional_info = std::nullopt);

    // copy ctor because of const members
    DataType(const DataType &other);

    DataType &operator=(const DataType &other) = default;

    bool operator==(const DataType &other) const;

    friend std::ostream &operator<<(std::ostream &os, const DataType &dt);

    std::vector<std::string> get_class_hierarchy() const;

    // 'this' is the right side, so other = this
    bool is_polymorphic_assignable(const DataType &other) const;
};

// Hash function for DataType
namespace std
{
    template <>
    struct hash<DataType>
    {
        std::size_t operator()(const DataType &dt) const
        {
            return std::hash<int>()(static_cast<int>(dt.type_name));
        }
    };
}
