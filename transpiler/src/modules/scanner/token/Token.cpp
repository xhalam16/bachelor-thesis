#include "scanner/token/Token.hpp"

Token::Token(TokenType type, std::string value) : type(type), value(value) {}

Token::Token() : type(T_UNKNOWN), value("") {}

TokenType Token::getType() const
{
    return type;
}

std::string Token::getValue() const
{
    return value;
}

std::ostream &operator<<(std::ostream &os, const Token &token)
{
    os << "Token(" << token_type_to_string(token.type) << ", " << token.value << ")";
    return os;
}

// overloads for Token
bool Token::operator==(const Token &other) const
{
    return this->type == other.type && this->value == other.value;
}

bool Token::operator!=(const Token &other) const
{
    return !(*this == other);
}

// overloads for TokenType
bool Token::operator==(const TokenType &other) const
{
    return this->type == other;
}

bool Token::operator!=(const TokenType &other) const
{
    return !(*this == other);
}
