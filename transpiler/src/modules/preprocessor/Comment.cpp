/**
 * @file Comment.cpp
 * @brief Implementation of the Comment class
 * @see Comment.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#include "preprocessor/Comment.hpp"

Comment::Comment(const std::string &content, bool is_multi_line)
    : content(content), is_multi_line(is_multi_line) {}
