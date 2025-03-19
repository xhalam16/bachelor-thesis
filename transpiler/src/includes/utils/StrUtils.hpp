#pragma once
#include <string>
#include <vector>
#include <regex>
#include <iostream>

class StrUtils
{
public:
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
            nPos = str.find(substr, nPos + 1);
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
};
