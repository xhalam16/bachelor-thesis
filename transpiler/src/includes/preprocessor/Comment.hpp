#pragma once
#include <string>

struct Comment
{

    std::string content;

    bool is_multi_line;

    Comment(const std::string &content, bool is_multi_line = false);
};
