#pragma once
#include "TokenType.hpp"
#include <string>
#include <iostream>

class Token
{

    TokenType type;
    std::string value;

public:
    Token(TokenType type, std::string value = "");

    Token();

    TokenType getType() const;
    std::string getValue() const;

    friend std::ostream &operator<<(std::ostream &os, const Token &token);

    bool operator==(const Token &other) const;

    bool operator==(const TokenType &other) const;

    bool operator!=(const Token &other) const;

    bool operator!=(const TokenType &other) const;
};
