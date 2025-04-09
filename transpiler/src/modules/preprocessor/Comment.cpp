#include "preprocessor/Comment.hpp"

Comment::Comment(const std::string &content, bool is_multi_line)
    : content(content), is_multi_line(is_multi_line) {}
