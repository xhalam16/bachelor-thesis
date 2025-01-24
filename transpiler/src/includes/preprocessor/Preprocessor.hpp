#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <regex>
#include "core/PreprocessingState.hpp"
#include "core/PreprocessingStrategy.hpp"

class Preprocessor
{

    std::string content;

    std::string file_name;

    void set_content(const std::ifstream &file);

    PreprocessingStrategy *strategy;

public:
    Preprocessor(const std::string &fpath, PreprocessingStrategy *strategy = nullptr);

    std::string &process();

    void set_strategy(PreprocessingStrategy *strategy);

    void set_content(const std::string &content);

    ~Preprocessor() noexcept = default;
};
