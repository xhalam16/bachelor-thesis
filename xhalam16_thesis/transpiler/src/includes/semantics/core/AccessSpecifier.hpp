/**
 * @file AccessSpecifier.hpp
 * @brief Header file for the AccessSpecifier representation
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include <iostream>
#include "utils/StrUtils.hpp"
#include "exceptions/Exceptions.hpp"

/**
 * @enum AccessSpecifier
 *
 * @brief Enum class for access specifiers
 */
enum class AccessSpecifier : uint8_t
{
    PUBLIC,
    PROTECTED,
    PRIVATE,

    UNUSED
};

// Each include file should have its own access specifier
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
        // current_access_specifier = AccessSpecifier::PUBLIC;
        set_access_specifier(AccessSpecifier::PUBLIC);
    }
    else if (access_specifier == "protected")
    {
        // current_access_specifier = AccessSpecifier::PROTECTED;
        set_access_specifier(AccessSpecifier::PROTECTED);
    }
    else if (access_specifier == "private")
    {
        // current_access_specifier = AccessSpecifier::PRIVATE;
        set_access_specifier(AccessSpecifier::PRIVATE);
    }
    else
    {
        throw GeneralError("Invalid access specifier");
    }
}

inline void member_name_to_access_specifier(const std::string &member_name)
{

    AccessSpecifier spec = AccessSpecifier::PUBLIC;
    if (StrUtils::starts_with(member_name, "__"))
    {
        spec = AccessSpecifier::PRIVATE;
    }
    else if (StrUtils::starts_with(member_name, "_"))
    {
        spec = AccessSpecifier::PROTECTED;
    }
    set_access_specifier(spec);
}

inline AccessSpecifier access_specifier_from_string(const std::string &access_specifier)
{
    if (access_specifier == "public")
    {
        return AccessSpecifier::PUBLIC;
    }
    else if (access_specifier == "protected")
    {
        return AccessSpecifier::PROTECTED;
    }
    else if (access_specifier == "private")
    {
        return AccessSpecifier::PRIVATE;
    }
    else
    {
        throw GeneralError("Invalid access specifier");
    }
}
