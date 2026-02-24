/**
 * @file Preprocessor.hpp
 * @brief Header file for the Preprocessor class
 *
 * @author Marek Halamka (xhalam16)
 * @date December 2024
 */

#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <regex>
#include "PreprocessingStrategy.hpp"

/**
 * @class Preprocessor
 * @brief Class for preprocessing source code files
 * @note This class is responsible for reading the content of a file and applying a preprocessing strategy to it.
 */
class Preprocessor
{

    std::string content;

    std::string file_name;

    void set_content(const std::istream &file);

    PreprocessingStrategy *strategy;

public:
    Preprocessor(const std::string &fpath, PreprocessingStrategy *strategy = nullptr);

    std::string &process();

    void set_strategy(PreprocessingStrategy *strategy);

    void set_content(const std::string &content);

    ~Preprocessor() noexcept = default;
};
