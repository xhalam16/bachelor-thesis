#pragma once
#include <iostream>

enum class AccessSpecifier : uint8_t
{
    PUBLIC,
    PROTECTED,
    PRIVATE,

    UNUSED
};

static AccessSpecifier current_access_specifier = AccessSpecifier::PUBLIC;

inline void set_access_specifier(const AccessSpecifier access_specifier)
{
    current_access_specifier = access_specifier;
}

inline void reset_access_specifier()
{
    current_access_specifier = AccessSpecifier::PUBLIC;
}

inline AccessSpecifier get_access_specifier()
{
    return current_access_specifier;
}

inline std::string access_spec_to_string()
{
    switch (current_access_specifier)
    {
    case AccessSpecifier::PUBLIC:
        return "public";
    case AccessSpecifier::PROTECTED:
        return "protected";
    case AccessSpecifier::PRIVATE:
        return "private";
    default:
        return "unknown";
    }
}

inline void to_access_specifier(const std::string &access_specifier)
{
    if (access_specifier == "public")
    {
        current_access_specifier = AccessSpecifier::PUBLIC;
    }
    else if (access_specifier == "protected")
    {
        current_access_specifier = AccessSpecifier::PROTECTED;
    }
    else if (access_specifier == "private")
    {
        current_access_specifier = AccessSpecifier::PRIVATE;
    }
    else
    {
        throw std::invalid_argument("Invalid access specifier");
    }
}
