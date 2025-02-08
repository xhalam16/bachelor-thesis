#pragma once
#include <string>

class StrUtils
{
public:
    static inline bool starts_with(const std::string &str, const std::string &prefix)
    {
        return str.rfind(prefix, 0) == 0;
    }
};
