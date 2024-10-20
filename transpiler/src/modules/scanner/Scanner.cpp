#include "scanner/Scanner.hpp"

Scanner::Scanner(const std::string &content, const TokenRegexMappingType &regex_mapping) : content(content), regex_mapping(regex_mapping)
{
    this->line = 1;
    this->current_pos = 0;
}

void Scanner::skipWhitespace()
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

Token Scanner::nextToken()
{

    this->skipWhitespace();

    if (this->current_pos >= this->content.length())
    {
        return Token(T_EOF);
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
            std::string value = num_groups == 1 ? whole_match : match[num_groups - 1].str();

            this->current_pos += whole_match.length();
            return Token(type, value);
        }
    }

    return Token();
}
