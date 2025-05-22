/**
 * @file PreprocessingStrategy.cpp
 * @brief Implementation of the PreprocessingStrategy class
 * @see PreprocessingStrategy.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date December 2024
 */

#include "preprocessor/PreprocessingStrategy.hpp"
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

PreprocessingStrategy::PreprocessingState PreprocessingStrategy::get_state() const
{
    return state;
}

void PreprocessingStrategy::set_state(PreprocessingState state)
{
    this->state = state;
}

std::string PreprocessingStrategy::file_get_contents(const std::istream &file) const
{
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
