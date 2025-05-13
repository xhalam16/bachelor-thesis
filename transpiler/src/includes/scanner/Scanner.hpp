/**
 * @file Scanner.hpp
 * @brief Header file for the Scanner class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include <string>
#include <tuple>
#include "token/Token.hpp"
#include "token/TokenRegexMapping.hpp"
#include "LexAnalysisStrategy.hpp"
#include <stack>
#include "exceptions/Exceptions.hpp"

/**
 * @class Scanner
 * @brief Class responsible for lexical analysis of source code
 *
 * @tparam TokenType The type of tokens to be used in the scanner
 */
template <typename TokenType>
class Scanner
{

    unsigned line;

    unsigned current_pos;

    std::string content;

    LexAnalysisStrategy<TokenType> *strategy;

    TokenRegexMappingType<TokenType> regex_mapping;

    std::stack<unsigned> indent_stack;

    std::stack<Token<TokenType>> indent_dedents_tokens;

    Token<TokenType> last_token;

    void skip_whitespace();

    void handle_indentation();

    void copy(const Scanner<TokenType> &other);

public:
    Scanner(std::string &content, LexAnalysisStrategy<TokenType> *strategy = nullptr);

    Scanner(const Scanner<TokenType> &other);

    Scanner();

    Scanner<TokenType> &operator=(const Scanner<TokenType> &other);

    void set_strategy(LexAnalysisStrategy<TokenType> *strategy);

    void set_content(const std::string &content);

    void reset_content();

    ~Scanner() noexcept = default;

    Token<TokenType> next_token();

    Token<TokenType> peek_token();

    Token<TokenType> tokenize(const std::string &value);

    std::string get_current_position() const;
};

// Include template specifications
#include "../templates/Scanner.tpp"
