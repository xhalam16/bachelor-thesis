/**
 * @file TokenRegexMapping.hpp
 * @brief Header file for the important typedefs and macro regarding lexem mapping
 *
 * @author Marek Halamka (xhalam16)
 * @date December 2024
 */

#pragma once

#include <regex>
#include <vector>
#include "TokenType.hpp"

#define KEYWORD_REGEX(keyword) regex(R"(\b)" keyword R"(\b)")
#define KEYWORD_REGEX_I(keyword) regex(R"(\b)" keyword R"(\b)", regex_constants::icase)
#define REGEX(r) regex(r)

using RegexType = std::regex;
template <typename TokenType>
using RegexTokenTypePair = std::pair<TokenType, RegexType>;

template <typename TokenType>
using TokenRegexMappingType = std::vector<RegexTokenTypePair<TokenType>>;
