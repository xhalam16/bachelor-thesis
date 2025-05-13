/**
 * @file ArgParser.tpp
 * @brief Template implementation for the ArgParser class
 *
 * @author Marek Halamka (xhalam16)
 * @date May 2025
 */

#pragma once

#include "utils/ArgParser.hpp"
#include <sstream>

template <typename T>
T ArgParser::get(const std::string &name) const
{
    for (const auto &arg : arguments)
    {
        if (arg->eq(name))
        {
            return convert<T>(arg->get_value());
        }
    }
    throw std::invalid_argument("Argument not found: " + name);
}

template <typename T>
T ArgParser::get(const std::string &name, std::function<T(const std::string &)> converter) const
{
    for (const auto &arg : arguments)
    {
        if (arg->eq(name))
        {
            return converter(arg->get_value());
        }
    }
    throw std::invalid_argument("Argument not found: " + name);
}

template <typename T>
T ArgParser::convert(const std::string &value) const
{
    std::istringstream iss(value);
    T result;
    iss >> result;
    if (iss.fail())
    {
        throw std::invalid_argument("Invalid conversion for argument: " + value);
    }
    return result;
}

// template <>
// bool ArgParser::convert<bool>(const std::string &value) const
// {
//     return value == TRUTH_STRING;
// }
