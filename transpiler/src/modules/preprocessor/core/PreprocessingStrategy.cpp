#include "preprocessor/core/PreprocessingStrategy.hpp"
#include <sstream>
#include <fstream>
#include <iostream>

void PreprocessingStrategy::set_file_name(const std::string &file_name)
{
    this->file_name = file_name;
}

void PreprocessingStrategy::reset_state()
{
    state = PreprocessingState::INITIAL;
}

void PreprocessingStrategy::set_loading_code_state()
{
    state = PreprocessingState::LOADING_CODE;
}

PreprocessingState PreprocessingStrategy::get_state() const
{
    return state;
}

void PreprocessingStrategy::set_state(PreprocessingState state)
{
    this->state = state;
}

std::string PreprocessingStrategy::file_get_contents(const std::ifstream &file) const
{
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
