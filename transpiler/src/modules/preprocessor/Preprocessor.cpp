/**
 * @file Preprocessor.cpp
 * @brief Implementation of the Preprocessor class
 * @see Preprocessor.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date December 2024
 */

#include "preprocessor/Preprocessor.hpp"
#include <iostream>
#include "exceptions/Exceptions.hpp"
#include "utils/Utility.hpp"

Preprocessor::Preprocessor(const std::string &fpath, PreprocessingStrategy *strategy) : file_name(fpath), strategy(strategy)
{

    if (fpath == STDIN_STR_REPR || fpath == "-")
    {
        this->set_content(std::cin);
    }
    else
    {
        std::ifstream file(fpath);
        if (!file.is_open())
        {
            throw GeneralError("File not found: " + fpath);
        }

        this->set_content(file);
    }
}

void Preprocessor::set_strategy(PreprocessingStrategy *strategy)
{
    this->strategy = strategy;
}

void Preprocessor::set_content(const std::string &content)
{
    this->content = content;
}

void Preprocessor::set_content(const std::istream &file)
{
    this->content = this->strategy->file_get_contents(file);
}

std::string &Preprocessor::process()
{

    if (this->strategy == nullptr)
        throw GeneralError("Preprocessor: No strategy set");

    this->strategy->set_file_name(this->file_name);
    this->strategy->process(this->content);

    return this->content;
}
