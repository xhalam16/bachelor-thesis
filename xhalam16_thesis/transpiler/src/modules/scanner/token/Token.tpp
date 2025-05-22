/**
 * @file Token.tpp
 * @brief Template implementation for the Token structure
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once

#include "scanner/token/Token.hpp"

template <typename TokenType>
Token<TokenType>::Token(TokenType type, std::string value) : type(type), value(value) {}

template <typename TokenType>
Token<TokenType>::Token() : Token(TokenType::T_UNKNOWN) {}

template <typename TokenType>
const TokenType &Token<TokenType>::get_type() const
{
    return type;
}

template <typename TokenType>
const std::string &Token<TokenType>::get_value() const
{
    return value;
}

template <typename TokenType>
std::ostream &operator<<(std::ostream &os, const Token<TokenType> &token)
{
    os << "Token(" << token_type_to_string(token.type) << ", " << token.value << ")";
    return os;
}

template <typename TokenType>
// overloads for Token
bool Token<TokenType>::operator==(const Token<TokenType> &other) const
{
    return this->type == other.type && this->value == other.value;
}

template <typename TokenType>
bool Token<TokenType>::operator!=(const Token<TokenType> &other) const
{
    return !(*this == other);
}

template <typename TokenType>
// overloads for TokenType
bool Token<TokenType>::operator==(const TokenType &other) const
{
    return this->type == other;
}

template <typename TokenType>
bool Token<TokenType>::operator!=(const TokenType &other) const
{
    return !(*this == other);
}

template <typename TokenType>
template <typename... Rest>
bool Token<TokenType>::is_any(TokenType first, Rest... rest) const
{
    if constexpr (sizeof...(rest) == 0)
    {
        // Base case: no more arguments left
        return this->type == first;
    }
    else
    {
        // Recursive case
        return this->type == first || this->is_any(rest...);
    }
}

template <typename TokenType>
bool Token<TokenType>::val_equals(const std::string &value) const
{
    if (this->is_any(TokenType::T_INTEGER, TokenType::T_FLOAT,
                     TokenType::T_IDENTIFIER, TokenType::T_STRING))
    {
        return true;
    }
    else if (this->type == TokenType::T_EOL)
    {
        return value == "EOL";
    }
    else if (this->type == TokenType::T_INDENT)
    {
        return value == "INDENT";
    }
    else if (this->type == TokenType::T_DEDENT)
    {
        return value == "DEDENT";
    }

    return this->value == value;
}

template <typename TokenType>
long Token<TokenType>::as_integer() const
{

    if (this->type != TokenType::T_INTEGER)
    {
        throw std::runtime_error("Token is not an integer");
    }

    return std::stol(this->value);
}

template <typename TokenType>
double Token<TokenType>::as_float() const
{
    if (this->type != TokenType::T_FLOAT)
    {
        throw std::runtime_error("Token is not a float");
    }

    return std::stod(this->value);
}
