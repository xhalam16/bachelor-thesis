#pragma once

#include <regex>
#include <vector>
#include "TokenType.hpp"

#define KEYWORD_REGEX(keyword) regex(R"(\b)" keyword R"(\b)")
#define KEYWORD_REGEX_I(keyword) regex(R"(\b)" keyword R"(\b)", regex_constants::icase)
#define REGEX(r) regex(r)

using RegexType = std::regex;
using RegexTokenTypePair = std::pair<TokenType, RegexType>;

using TokenRegexMappingType = std::vector<RegexTokenTypePair>;

namespace TokenRegexMap
{
    extern const TokenRegexMappingType mapping;
}
