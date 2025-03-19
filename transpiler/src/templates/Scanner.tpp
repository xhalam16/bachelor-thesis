#pragma once

#include "scanner/Scanner.hpp"

template <typename TokenType>
Scanner<TokenType>::Scanner(std::string &content,
                            LexAnalysisStrategy<TokenType> *strategy) : line(1), current_pos(0), content(content), strategy(strategy)
{
}

template <typename TokenType>
Scanner<TokenType>::Scanner() : line(1), current_pos(0), content(""), strategy(nullptr)
{
}

template <typename TokenType>
void Scanner<TokenType>::set_strategy(LexAnalysisStrategy<TokenType> *strategy)
{
    this->strategy = strategy;
    this->regex_mapping = strategy->get_regex_mapping();
}

template <typename TokenType>
void Scanner<TokenType>::skip_whitespace()
{
    unsigned &p = this->current_pos;
    while (p < this->content.length() && std::isspace(this->content[p]))
    {
        if (this->content[p] == '\n')
        {
            this->line++;
        }
        p++;
    }
}

template <typename TokenType>
Token<TokenType> Scanner<TokenType>::next_token()
{

    if (this->strategy == nullptr)
    {
        throw std::runtime_error("Scanner strategy not set");
    }

    this->skip_whitespace();

    if (this->current_pos >= this->content.length())
    {
        return Token<TokenType>(TokenType::T_EOF);
    }

    for (const auto &pair : this->regex_mapping)
    {
        TokenType type = pair.first;
        RegexType regex = pair.second;

        std::smatch match;

        std::string::const_iterator begin_position = this->content.begin() + this->current_pos;
        std::string::const_iterator end_position = this->content.end();

        if (std::regex_search(begin_position, end_position, match, regex, std::regex_constants::match_continuous))
        {
            // if there are capturing groups, we want to return the last one
            size_t num_groups = match.size();
            std::string whole_match = match.str();

            std::string value = (num_groups == 1 || type == TokenType::T_STRING)
                                    ? whole_match
                                    : match[num_groups - 1].str();

            this->current_pos += whole_match.length();
            return Token<TokenType>(type, value);
        }
    }

    return Token<TokenType>();
}

template <typename TokenType>
void Scanner<TokenType>::set_content(const std::string &content)
{
    this->reset_content();
    this->content = content;
}

template <typename TokenType>
void Scanner<TokenType>::reset_content()
{
    this->content = "";
    this->line = 1;
    this->current_pos = 0;
}

template <typename TokenType>
Token<TokenType> Scanner<TokenType>::peek_token()
{
    unsigned saved_pos = this->current_pos;
    Token<TokenType> token = this->next_token();
    this->current_pos = saved_pos;

    for (const auto &c : token.get_value())
    {
        if (c == '\n')
        {
            this->line--;
        }
    }

    return token;
}

template <typename TokenType>
ScannerSavePoint Scanner<TokenType>::save()
{
    unsigned l = this->line, cp = this->current_pos;
    std::string c = this->content;
    return {l, cp, c};
}

template <typename TokenType>
void Scanner<TokenType>::restore(ScannerSavePoint &save_point)
{
    this->line = std::get<0>(save_point);
    this->current_pos = std::get<1>(save_point);
    this->content = std::get<2>(save_point);
}

template <typename TokenType>
Token<TokenType> Scanner<TokenType>::tokenize(const std::string &value)
{
    if (value == "")
    {
        return Token<TokenType>(TokenType::T_EOF);
    }

    for (const auto &pair : this->regex_mapping)
    {
        TokenType type = pair.first;
        RegexType regex = pair.second;

        std::smatch match;

        if (std::regex_search(value, match, regex, std::regex_constants::match_continuous))
        {
            // if there are capturing groups, we want to return the last one
            size_t num_groups = match.size();
            std::string whole_match = match.str();
            std::string value = num_groups == 1 ? whole_match : match[num_groups - 1].str();

            return Token<TokenType>(type, value);
        }
    }

    return Token<TokenType>();
}
