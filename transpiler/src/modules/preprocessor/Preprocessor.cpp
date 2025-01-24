#include "preprocessor/Preprocessor.hpp"
#include <iostream>

Preprocessor::Preprocessor(const std::string &fpath, PreprocessingStrategy *strategy) : file_name(fpath), strategy(strategy)
{

    std::ifstream file(fpath);
    if (!file.is_open())
    {
        throw std::runtime_error("File not found");
    }

    this->set_content(file);
}

void Preprocessor::set_strategy(PreprocessingStrategy *strategy)
{
    this->strategy = strategy;
}

void Preprocessor::set_content(const std::string &content)
{
    this->content = content;
}

void Preprocessor::set_content(const std::ifstream &file)
{
    this->content = this->strategy->file_get_contents(file);
}

std::string &Preprocessor::process()
{

    if (this->strategy == nullptr)
        throw std::runtime_error("Strategy not set");

    this->strategy->set_file_name(this->file_name);
    this->strategy->process(this->content);

    return this->content;
}
