// #include "scanner/token/Token.hpp"
#pragma once

#include "scanner/token/Token.hpp"

template <typename TokenType>
Token<TokenType>::Token(TokenType type, std::string value) : type(type), value(value) {}

template <typename TokenType>
Token<TokenType>::Token() : type(TokenType::T_UNKNOWN), value("") {}

template <typename TokenType>
TokenType Token<TokenType>::get_type() const
{
    return type;
}

template <typename TokenType>
std::string Token<TokenType>::get_value() const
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
    return this->type == first || is_any(rest...);
}
