#pragma once
#include "TokenType.hpp"
#include <string>
#include <iostream>

// Template friends problem -- via. https://isocpp.org/wiki/faq/templates#template-friends
template <typename TokenType>
struct Token; // pre-declare the template class itself
template <typename TokenType>
std::ostream &operator<<(std::ostream &other, const Token<TokenType> &token);

template <typename TokenType>
struct Token
{

    TokenType type;
    std::string value;

    Token(TokenType type, std::string value = "");

    Token();

    const TokenType &get_type() const;
    const std::string &get_value() const;

    template <typename... Rest>
    bool is_any(TokenType first, Rest... rest) const;

    // Template friends problem -- via. https://isocpp.org/wiki/faq/templates#template-friends
    friend std::ostream &operator<< <>(std::ostream &os, const Token<TokenType> &token);

    bool operator==(const Token<TokenType> &other) const;

    bool operator==(const TokenType &other) const;

    bool operator!=(const Token<TokenType> &other) const;

    bool operator!=(const TokenType &other) const;

    bool val_equals(const std::string &value) const;

    long as_integer() const;

    double as_float() const;
};

#include "../templates/Token.tpp"
