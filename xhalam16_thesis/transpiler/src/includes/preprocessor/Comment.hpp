/**
 * @file Comment.hpp
 * @brief Header file for the Comment structure
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#pragma once
#include <string>

/**
 * @struct Comment
 * @brief Structure representing a comment in the source code
 */
struct Comment
{

    std::string content;

    bool is_multi_line;

    Comment(const std::string &content, bool is_multi_line = false);
};
