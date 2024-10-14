#pragma once

#include <regex>
#include <vector>
#include "TokenType.hpp"

#define KEYWORD_REGEX(keyword) regex(R"(\b)" keyword R"(\b)")
#define KEYWORD_REGEX_I(keyword) regex(R"(\b)" keyword R"(\b)", regex_constants::icase)
#define REGEX(r) regex(r)

namespace TokenRegexMap
{
    using RegexType = std::regex;
    using RegexTokenTypePair = std::pair<TokenType, RegexType>;
    extern const std::vector<RegexTokenTypePair> mapping;
}
