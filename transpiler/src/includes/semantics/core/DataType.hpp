#pragma once
#include <string>
#include <vector>
#include <optional>
#include <unordered_set>
#include "languages/Language.hpp"
#include "utils/StrUtils.hpp"

// Forward declaration for hash function
struct DataType;
namespace std
{
    template <>
    struct hash<DataType>;
}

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

    std::unordered_set<DataType> *array_types;

    DataType();

    DataType(const DataTypeEnum &type, const std::optional<std::string> &additional_info = std::nullopt);

    // copy ctor because of const members
    DataType(const DataType &other);

    DataType(DataType &&other) noexcept;

    DataType &operator=(const DataType &other);

    DataType &operator=(DataType &&other) noexcept;

    bool operator==(const DataType &other) const;

    friend std::ostream &operator<<(std::ostream &os, const DataType &dt);

    std::vector<std::string> get_class_hierarchy() const;

    // 'this' is the right side, so other = this
    bool is_polymorphic_assignable(const DataType &other) const;

    bool is_instance_of(const std::string &class_name) const;

    static std::unordered_set<DataType> from_string(const std::string &type_str, Language src_lang);

    const std::unordered_set<DataType> &get_array_types() const;

    void set_array_types(const std::unordered_set<DataType> &array_types);

    static std::unordered_set<DataType> datatype_any();

    ~DataType();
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
