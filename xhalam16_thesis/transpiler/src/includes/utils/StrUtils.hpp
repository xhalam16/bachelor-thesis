/**
 * @file StrUtils.hpp
 * @brief Header file for the StrUtils class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include <string>
#include <vector>
#include <regex>
#include <iostream>

/**
 * @class StrUtils
 *
 * @brief Class for string utility functions
 *
 * @note It provides various utility functions for string manipulation
 */
class StrUtils
{
public:
    static inline void to_lower(std::string &s)
    {
        for (char &c : s)
        {
            c = std::tolower(c);
        }
    }

    static inline bool starts_with(const std::string &str, const std::string &prefix)
    {
        return str.rfind(prefix, 0) == 0;
    }

    static inline bool ends_with(const std::string &str, const std::string &suffix)
    {
        return str.size() >= suffix.size() && str.rfind(suffix) == (str.size() - suffix.size());
    }

    static inline bool contains(const std::string &str, const std::string &substr)
    {
        return str.find(substr) != std::string::npos;
    }

    static inline void capitalize(std::string &str)
    {
        if (!str.empty())
        {
            str[0] = std::toupper(str[0]);
        }
    }

    static inline size_t occurence(const std::string &str, const std::string &substr)
    {
        size_t count = 0;
        size_t nPos = str.find(substr, 0); // first occurrence
        while (nPos != std::string::npos)
        {
            count++;
            nPos = str.find(substr, nPos + 1); // (n+1)th occurrence
        }

        return count;
    }

    // Does NOT account for further nesting
    static inline size_t occurence_of_inside(const std::string &str, char of, char inside1, char inside2, size_t max_nest_lvl = 1)
    {
        size_t cnt = 0;
        bool inside = false;
        size_t level = 0;
        for (const char c : str)
        {
            if (c == of && inside && level == max_nest_lvl)
            {
                cnt++;
            }
            else if (c == inside1 || c == '[')
            {
                inside = true;
                level++;
            }
            else if (c == inside2 || c == ']')
            {
                level--;
                if (level == 0)
                {
                    inside = false;
                }
            }
        }

        return cnt;
    }

    static inline void trim(std::string &str, char left, char right)
    {
        size_t start_ix = 0;
        size_t end_ix = str.size();

        while (start_ix < end_ix && str[start_ix] == left && str[end_ix - 1] == right)
        {
            start_ix++;
            end_ix--;
        }

        str = str.substr(start_ix, end_ix - start_ix);
    }

    static inline void trim(std::string &str, char c)
    {
        return trim(str, c, c);
    }

    static inline void trim_whitespace(std::string &str)
    {
        ltrim_whitespace(str);
        rtrim_whitespace(str);
    }

    static inline void ltrim(std::string &str, char c)
    {
        size_t start_ix = 0;
        size_t end_ix = str.size();

        while (start_ix < end_ix && str[start_ix] == c)
        {
            start_ix++;
        }

        str = str.substr(start_ix, end_ix - start_ix);
    }

    static inline void ltrim_whitespace(std::string &str)
    {
        ltrim(str, ' ');
        ltrim(str, '\t');
        ltrim(str, '\n');
        ltrim(str, '\r');
    }

    static inline void rtrim(std::string &str, char c)
    {
        size_t start_ix = 0;
        size_t end_ix = str.size();

        while (start_ix < end_ix && str[end_ix - 1] == c)
        {
            end_ix--;
        }

        str = str.substr(start_ix, end_ix - start_ix);
    }

    static inline void rtrim_whitespace(std::string &str)
    {
        rtrim(str, ' ');
        rtrim(str, '\t');
        rtrim(str, '\n');
        rtrim(str, '\r');
    }

    static inline std::string escape_double_quotes(const std::string &str)
    {
        std::string res;
        for (const char c : str)
        {
            if (c == '"')
            {
                res += "\\";
            }
            res += c;
        }

        return res;
    }

    static inline std::vector<std::string> extract_pattern(const std::string &str, const std::regex &pattern)
    {
        std::vector<std::string> res;

        std::sregex_iterator iter(str.begin(), str.end(), pattern);
        std::sregex_iterator end;

        for (; iter != end; ++iter)
        {
            size_t count = iter->size();

            res.push_back(iter->str(count - 1));
        }

        return res;
    }

    static inline std::string replace_all(const std::string &str, const std::regex &pattern, const std::string &replacement)
    {
        return std::regex_replace(str, pattern, replacement);
    }

    static inline std::vector<std::string> split(const std::string &str, const std::string &delimiter)
    {
        std::vector<std::string> tokens;
        size_t start = 0;
        size_t end = str.find(delimiter);

        while (end != std::string::npos)
        {
            tokens.push_back(str.substr(start, end - start));
            start = end + delimiter.length();
            end = str.find(delimiter, start);
        }

        tokens.push_back(str.substr(start, end));

        return tokens;
    }

    static inline std::string join(const std::vector<std::string> &tokens, const std::string &delimiter)
    {
        std::string result;
        for (size_t i = 0; i < tokens.size(); ++i)
        {
            result += tokens[i];
            if (i != tokens.size() - 1)
            {
                result += delimiter;
            }
        }
        return result;
    }
};
