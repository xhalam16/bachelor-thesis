/**
 * @file ExpressionParserStackElement.cpp
 * @brief Implementation of the ExpressionParserStackElement structure
 * @see ExpressionParserStackElement.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#include "parser/core/ExpressionParserStackElement.hpp"
#include "scanner/token/Token.hpp"

using Any = void *;

ExpressionParserStackElement::ExpressionParserStackElement(const void *data, SymbolType type) : data(data), type(type) {}

bool ExpressionParserStackElement::is_terminal() const
{
    return this->type == SymbolType::TERMINAL;
}

bool ExpressionParserStackElement::is_nonterminal() const
{
    return this->type == SymbolType::NONTERMINAL;
}

bool ExpressionParserStackElement::is_shifter() const
{
    return this->type == SymbolType::SHIFTER;
}

bool ExpressionParserStackElement::is_end_marker() const
{
    return this->type == SymbolType::END_MARKER;
}

bool ExpressionParserStackElement::operator==(const ExpressionParserStackElement &other) const
{
    if (this->type != other.type)
    {
        return false;
    }

    switch (this->type)
    {
    case SymbolType::TERMINAL:
    {
        const Token<Any> *t1 = static_cast<const Token<Any> *>(this->data);
        const Token<Any> *t2 = static_cast<const Token<Any> *>(other.data);
        return (*t1).get_value() == (*t2).get_value();
        break;
    }
    default:
    {
        const std::string *s1 = static_cast<const std::string *>(this->data);
        const std::string *s2 = static_cast<const std::string *>(other.data);
        return *s1 == *s2;
        break;
    }
    }
}

bool ExpressionParserStackElement::operator!=(const ExpressionParserStackElement &other) const
{
    return !(*this == other);
}

std::string ExpressionParserStackElement::to_string() const
{
    switch (this->type)
    {
    case SymbolType::TERMINAL:
        return static_cast<const Token<Any> *>(this->data)->get_value();
        break;

    case SymbolType::NONTERMINAL:
    case SymbolType::END_MARKER:
    case SymbolType::SHIFTER:
        return *static_cast<const std::string *>(this->data);
        break;

    default:
        return "Unknown";
        break;
    }
}
