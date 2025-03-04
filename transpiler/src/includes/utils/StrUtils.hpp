#pragma once
#include <string>

class StrUtils
{
public:
    static inline bool starts_with(const std::string &str, const std::string &prefix)
    {
        return str.rfind(prefix, 0) == 0;
    }

    static inline bool ends_with(const std::string &str, const std::string &suffix)
    {
        return str.size() >= suffix.size() && str.rfind(suffix) == (str.size() - suffix.size());
    }

    static inline bool contains(const std::string &str, const std::string &substr)
    {
        return str.find(substr) != std::string::npos;
    }
};
