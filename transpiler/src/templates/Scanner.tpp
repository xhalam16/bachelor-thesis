/**
 * @file Scanner.tpp
 * @brief Template implementation for the Scanner class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once

#include "scanner/Scanner.hpp"

template <typename TokenType>
Scanner<TokenType>::Scanner(std::string &content,
                            LexAnalysisStrategy<TokenType> *strategy) : line(1), current_pos(0), content(content), strategy(strategy), last_token()
{
    this->indent_stack.push(0);
}

template <typename TokenType>
Scanner<TokenType>::Scanner() : line(1), current_pos(0), content(""), strategy(nullptr), last_token()
{
    this->indent_stack.push(0);
}

template <typename TokenType>
void Scanner<TokenType>::copy(const Scanner<TokenType> &other)
{
    this->line = other.line;
    this->current_pos = other.current_pos;
    this->content = other.content;
    this->strategy = other.strategy;
    this->regex_mapping = other.regex_mapping;
    this->indent_stack = other.indent_stack;
    this->indent_dedents_tokens = other.indent_dedents_tokens;
    this->last_token = other.last_token;
    // this->last_token = Token<TokenType>();
}

template <typename TokenType>
Scanner<TokenType>::Scanner(const Scanner<TokenType> &other)
{
    this->copy(other);
}

template <typename TokenType>
Scanner<TokenType> &Scanner<TokenType>::operator=(const Scanner<TokenType> &other)
{
    if (this != &other)
    {
        this->copy(other);
    }

    return *this;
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

            if (this->strategy->handle_indentation())
            {
                while (p + 1 <= this->content.length() && this->content[p + 1] == '\n')
                {
                    p++;
                }

                break;
            }
        }
        p++;
    }
}

template <typename TokenType>
Token<TokenType> Scanner<TokenType>::next_token()
{

    if (this->strategy == nullptr)
    {
        throw GeneralError("Scanner strategy not set");
    }

    // this->skip_whitespace();
    if (last_token != TokenType::T_EOL || !this->strategy->handle_indentation())
    {
        this->skip_whitespace();
    }

    if (this->strategy->handle_indentation() && (this->current_pos == 0 || last_token == TokenType::T_EOL))
    {
        this->handle_indentation();
    }

    if (!this->indent_dedents_tokens.empty() && this->strategy->handle_indentation())
    {
        Token<TokenType> token = this->indent_dedents_tokens.top();
        this->indent_dedents_tokens.pop();

        return last_token = token;
    }
    else if (this->current_pos >= this->content.length())
    {
        return last_token = Token<TokenType>(TokenType::T_EOF);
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
            if (type == TokenType::T_COMMENT)
            {

                this->current_pos += 1; // Skip the newline character
                last_token = Token<TokenType>(TokenType::T_EOL);

                this->line++;
                return Token<TokenType>(TokenType::T_COMMENT, value);
            }
            last_token = Token<TokenType>(type, value);
            this->strategy->change_token_type(type, this->peek_token().get_type());

            if (type == TokenType::T_UNKNOWN)
            {
                throw LexerError("Unknown token " + value);
            }

            return last_token = Token<TokenType>(type, value);
        }
    }

    // return last_token = Token<TokenType>();
    throw LexerError("Invalid token at position " + std::to_string(this->current_pos) + ": " + this->content.substr(this->current_pos, 10));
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
    // this->line = 1;
    this->current_pos = 0;
    this->indent_stack = std::stack<unsigned>();
    this->indent_stack.push(0);
    this->indent_dedents_tokens = std::stack<Token<TokenType>>();
    this->last_token = Token<TokenType>();
}

template <typename TokenType>
Token<TokenType> Scanner<TokenType>::peek_token()
{

    Scanner<TokenType> save = *this;
    Token<TokenType> token = this->next_token();

    for (const auto &c : token.get_value())
    {
        if (c == '\n')
        {
            this->line--;
        }
    }
    *this = save;
    return token;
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

template <typename TokenType>
void Scanner<TokenType>::handle_indentation()
{
    size_t indent_count = 0;
    bool using_tabs = false, using_spaces = false;

    // Count leading spaces/tabs
    while (current_pos < content.length() && (content[current_pos] == ' ' || content[current_pos] == '\t'))
    {
        if (content[current_pos] == ' ')
        {
            using_spaces = true;
            indent_count++;
        }
        else
        {
            using_tabs = true;
            indent_count += 4; // Assuming tab width = 4 spaces
        }
        current_pos++;
    }

    if (using_spaces && using_tabs)
    {
        throw IndentationError("Inconsistent use of tabs and spaces in indentation");
    }

    unsigned prev_indent = indent_stack.top();

    if (indent_count > prev_indent)
    {
        // Increase in indentation: push to stack and return INDENT
        VERBOSE_OUT("Increase in indentation: push to stack and return INDENT");
        indent_stack.push(indent_count);
        indent_dedents_tokens.push(Token<TokenType>(TokenType::T_INDENT));
    }
    else if (indent_count < prev_indent)
    {
        VERBOSE_OUT("Decrease in indentation: pop from stack and return DEDENT");
        while (!indent_stack.empty() && indent_count < indent_stack.top())
        {
            indent_stack.pop();
            indent_dedents_tokens.push(Token<TokenType>(TokenType::T_DEDENT));
        }
        if (indent_count != indent_stack.top())
        {
            std::cout << "indent count vs indent_stack top: " << indent_count << " vs " << indent_stack.top() << std::endl;
            throw IndentationError("Unindent does not match any outer indentation level");
        }
    }
    else
    {
        // No change in indentation
    }
}

template <typename TokenType>
std::string Scanner<TokenType>::get_current_position() const
{
    return std::to_string(this->line);
}
